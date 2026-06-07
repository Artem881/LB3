#include "pch.h"
#include <windows.h>
#include <iostream>
#include <fstream>

bool VerifyDllIntegrity(HMODULE hModule) {
    wchar_t dllPath[MAX_PATH];
    if (GetModuleFileName(hModule, dllPath, MAX_PATH) == 0) {
        return false;
    }

    std::ifstream file(dllPath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) return false;

    std::streamsize fileSize = file.tellg();
    if (fileSize <= 8) return false;
 
    std::streamsize dataSize = fileSize - 8;
    file.seekg(dataSize, std::ios::beg);

    unsigned long long expectedChecksum = 0;
    file.read(reinterpret_cast<char*>(&expectedChecksum), sizeof(expectedChecksum));

    file.seekg(0, std::ios::beg);
    unsigned long long calculatedChecksum = 0;

    const size_t bufferSize = 4096;
    char buffer[bufferSize];
    std::streamsize bytesLeft = dataSize;

    while (bytesLeft > 0) {
        std::streamsize toRead = (bytesLeft < (std::streamsize)bufferSize) ? bytesLeft : (std::streamsize)bufferSize;
        file.read(buffer, toRead);
        std::streamsize readNow = file.gcount();
        if (readNow <= 0) break;

        for (std::streamsize i = 0; i < readNow; ++i) {
            calculatedChecksum += static_cast<unsigned char>(buffer[i]);
        }
        bytesLeft -= readNow;
    }
    file.close();

    if (expectedChecksum == 0) {
        return true;
    }

    return (calculatedChecksum == expectedChecksum);
}

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        if (lpReserved == NULL) {
            OutputDebugStringA("[RsaDynamicLibrary] Завантажено ДИНАМІЧНО (LoadLibrary).\n");
        }
        else {
            OutputDebugStringA("[RsaDynamicLibrary] Завантажено СТАТИЧНО (Implicit Linkage).\n");
        }

        if (!VerifyDllIntegrity(hModule)) {
            OutputDebugStringA("[КРИТИЧНА ПОМИЛКА] Контрольна сума DLL не збігається! Модифікація файлу.\n");
            return FALSE;
        }
        break;

    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}