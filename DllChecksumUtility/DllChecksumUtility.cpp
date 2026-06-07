#include <iostream>
#include <fstream>
#include <vector>
#include <string>

unsigned long long CalculateBufferChecksum(const std::vector<char>& buffer, size_t length) {
    unsigned long long sum = 0;
    for (size_t i = 0; i < length; ++i) {
        sum += static_cast<unsigned char>(buffer[i]);
    }
    return sum;
}

int main(int argc, char* argv[]) {
    std::setlocale(LC_ALL, "Ukrainian");

    std::string dllPath = "RsaDynamicLibrary.dll";

    if (argc > 1) {
        dllPath = argv[1];
    }

    std::cout << "[УТИЛІТА] Обробка файлу: " << dllPath << "\n";

    std::ifstream inFile(dllPath, std::ios::binary | std::ios::ate);
    if (!inFile.is_open()) {
        std::cerr << "[ПОМИЛКА УТИЛІТИ] Не вдалося відкрити DLL для читання. Перевірте шлях!\n";
        return 1;
    }

    std::streamsize fileSize = inFile.tellg();
    inFile.seekg(0, std::ios::beg);

    std::vector<char> fileBuffer(fileSize);
    if (!inFile.read(fileBuffer.data(), fileSize)) {
        std::cerr << "[ПОМИЛКА] Помилка зчитування бінарного файлу.\n";
        return 1;
    }
    inFile.close();

    size_t dataSize = fileSize;

    std::cout << "Поточний розмір файлу: " << fileSize << " байт.\n";

    unsigned long long checksum = CalculateBufferChecksum(fileBuffer, dataSize);
    std::cout << "Обчислена контрольна сума (64-біт): " << checksum << "\n";

    std::ofstream outFile(dllPath, std::ios::binary | std::ios::app);
    if (!outFile.is_open()) {
        std::cerr << "[ПОМИЛКА УТИЛІТИ] Не вдалося відкрити DLL для запису!\n";
        return 1;
    }

    outFile.write(reinterpret_cast<const char*>(&checksum), sizeof(checksum));
    outFile.close();

    std::cout << "[УСПІХ УТИЛІТИ] Контрольну суму успішно впроваджено в тіло DLL.\n";
    return 0;
}