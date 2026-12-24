#include <iostream>
#include <Windows.h>
#include <tlhelp32.h>
#include <vector>
#ifndef TH32CS_SNAPMODULE32
#define TH32CS_SNAPMODULE32 0x00000010
#endif

DWORD GetModuleBaseAddress(DWORD pID, const wchar_t* modname);
DWORD FindDMAAdy(HANDLE hProcess, DWORD startaddress, std::vector<DWORD>offsets);