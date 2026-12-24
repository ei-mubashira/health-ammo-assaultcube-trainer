#include "vec.h"
 

int main (){
    DWORD pID = 0;
    if (!GetWindowThreadProcessId(FindWindowA(NULL, "AssaultCube"), &pID)){
    std::cout << "Failed to obtain Process ID" << std::endl;
    Sleep(1000);
    return 1;
    }  
    else {
        std::cout << "Here is the process Id: " << pID << std::endl;
        Sleep(1000);
    }

    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pID);
    if (hProcess == NULL){
        std::cout<< "Failed to open process, try running with administrator" << std::endl;
        Sleep(1000);
        return 1;
    }
    DWORD modBaseAddress = GetModuleBaseAddress(pID, L"ac_client.exe");
    std::cout << "Here is the Module Address/t" << modBaseAddress << std::endl;
     
    DWORD playerOffset = 0x17E0A8;
    DWORD healthOffset = 0xEC;

    DWORD localPlayerObject = 0;

    ReadProcessMemory(
    hProcess,
    (LPCVOID)(modBaseAddress+playerOffset),
    &localPlayerObject,
    sizeof(localPlayerObject),
    NULL
    );

    int healthValue = 0;

    ReadProcessMemory(
        hProcess,
        (LPCVOID)(localPlayerObject+healthOffset),
        &healthValue,
        sizeof(healthValue),
        NULL
    );

    int newHealth = 10000;
    bool success = WriteProcessMemory(
    hProcess,
    (LPVOID)(localPlayerObject+healthOffset),
    &newHealth,
    sizeof(newHealth),
    NULL
    );

    if (!success){
        std::cout << "failed" << GetLastError()<<std::endl;
    }
    std::cout << newHealth << std::endl;

    DWORD ammoAddress = FindDMAAdy(hProcess, modBaseAddress + 0x17E0A8, {0x364, 0x14, 0x0});
    
    int currentAmmo = 0;
    ReadProcessMemory(
    hProcess,
    (LPCVOID)ammoAddress,
    &currentAmmo,
    sizeof(currentAmmo),
    NULL
    );
    
    int newAmmo = 10000;
    WriteProcessMemory(
    hProcess,
    (LPVOID)ammoAddress,
    &newAmmo,
    sizeof(newAmmo),
    NULL
    );

}