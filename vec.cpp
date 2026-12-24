#include "vec.h"


DWORD modBaseAddress = 0;
DWORD GetModuleBaseAddress(DWORD pID, const wchar_t* modname){
    
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE|TH32CS_SNAPMODULE32, pID);
    
    if(hSnap!=INVALID_HANDLE_VALUE){
        MODULEENTRY32W modEntry;
        modEntry.dwSize = sizeof(modEntry);
        Module32FirstW(hSnap, &modEntry);
    do{
       if(!_wcsicmp(modEntry.szModule, modname)){
        modBaseAddress = reinterpret_cast<DWORD>(modEntry.modBaseAddr);
        break;

       }
    }  while (Module32NextW(hSnap, &modEntry));  
       CloseHandle(hSnap);
    }
    return modBaseAddress;  
}

DWORD FindDMAAdy(HANDLE hProcess, DWORD startaddress, std::vector<DWORD>offsets){
    DWORD addr = startaddress;
    for (unsigned int i = 0; i < offsets.size(); i++){

        ReadProcessMemory(
        hProcess,
        (LPCVOID)addr,
        &addr,
        sizeof(addr),
        NULL
        );
        addr = addr + offsets[i];  
    }
    return addr;
}