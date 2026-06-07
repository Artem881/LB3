#include <windows.h>
#include <iostream>
#include <vector>
#include <clocale>

#define IDS_START           101
#define IDS_SUCCESS_LOAD    102
#define IDS_ERR_KEYS        103
#define IDS_TEST_PASSED     104
#define IDS_FINISH          105  
#define IDS_EXIT_HINT       106  

typedef bool (*FuncGenerateRSAKeyPair)(unsigned long long, unsigned long long, unsigned long long&, unsigned long long&, unsigned long long&);
typedef unsigned long long (*FuncRSACoreTransform)(unsigned long long, unsigned long long, unsigned long long);

std::wstring GetResourceString(HMODULE hResDll, UINT id) {
    wchar_t buffer[256];
    if (LoadStringW(hResDll, id, buffer, 256) > 0) {
        return std::wstring(buffer);
    }
    return L"Missing Resource";
}

int main() {
    std::setlocale(LC_ALL, "Ukrainian");

    std::cout << "=================================================================\n";
    std::cout << "Select Language / Оберiть мову iнтерфейсу:\n";
    std::cout << "1 - Українська (UA)\n";
    std::cout << "2 - English (EN)\n";
    std::cout << "=================================================================\n";
    std::cout << "Ваш вибiр / Your choice: ";

    int choice = 1;
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(32767, '\n');
        choice = 1;
    }

    HMODULE hResDll = NULL;
    if (choice == 1) {
        hResDll = LoadLibrary(L"ResourceLibraryUA.dll");
        std::setlocale(LC_ALL, "Ukrainian");
    }
    else {
        hResDll = LoadLibrary(L"ResourceLibraryEN.dll");
        std::setlocale(LC_ALL, "English");
    }

    if (hResDll == NULL) {
        std::cerr << "\n[ERROR] Не вдалося завантажити бiблiотеку ресурсiв мови!\n";
        return 1;
    }

    std::wcout << L"\n" << GetResourceString(hResDll, IDS_START) << L"\n\n";

    HMODULE hRsaDll = LoadLibrary(L"RsaDynamicLibrary.dll");
    if (hRsaDll == NULL) {
        std::cerr << "[КРИТИЧНА ПОМИЛКА ОС] Математичну бiблiотеку не завантажено.\n";
        FreeLibrary(hResDll);
        return 1;
    }

    std::wcout << GetResourceString(hResDll, IDS_SUCCESS_LOAD) << L"\n\n";

    FuncGenerateRSAKeyPair GenerateRSAKeyPair = (FuncGenerateRSAKeyPair)GetProcAddress(hRsaDll, "GenerateRSAKeyPair");
    FuncRSACoreTransform RSACoreTransform = (FuncRSACoreTransform)GetProcAddress(hRsaDll, "RSACoreTransform");

    if (GenerateRSAKeyPair == NULL || RSACoreTransform == NULL) {
        std::cerr << "Помилка зв'язування функцiй криптографiї.\n";
        FreeLibrary(hRsaDll);
        FreeLibrary(hResDll);
        return 1;
    }

    unsigned long long p0 = 74203, q0 = 74209, n0, e0, d0;
    unsigned long long p1 = 82499, q1 = 82507, n1, e1, d1;

    if (!GenerateRSAKeyPair(p0, q0, n0, e0, d0) || !GenerateRSAKeyPair(p1, q1, n1, e1, d1)) {
        std::wcout << GetResourceString(hResDll, IDS_ERR_KEYS) << L"\n";
        FreeLibrary(hRsaDll);
        FreeLibrary(hResDll);
        return 1;
    }

    std::vector<unsigned long long> t = { 987654321, 555444333, 1122334455 };

    for (size_t i = 0; i < t.size(); ++i) {
        unsigned long long ti = t[i];
        unsigned long long e1t = RSACoreTransform(ti, e1, n1);
        unsigned long long d1e1t = RSACoreTransform(e1t, d1, n1);

        if (d1e1t == ti) {
            std::wcout << L"Test " << i + 1 << L": " << GetResourceString(hResDll, IDS_TEST_PASSED) << L"\n";
        }
    }

    FreeLibrary(hRsaDll);

    std::wcout << L"\n=================================================================\n";
    std::wcout << GetResourceString(hResDll, IDS_FINISH) << L"\n";
    std::wcout << GetResourceString(hResDll, IDS_EXIT_HINT) << L"\n";

    FreeLibrary(hResDll); 

    std::cin.ignore(32767, '\n');
    std::cin.get();

    return 0;
}