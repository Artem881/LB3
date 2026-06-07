#include <iostream>
#include <vector>
#include <iomanip>
#include <clocale>
#include "RsaInterface.h"

int main() {
    std::setlocale(LC_ALL, "Ukrainian");

    std::cout << "=================================================================\n";
    std::cout << "   ЛАБОРАТОРНА РОБОТА №2: ДЕМОНСТРАЦiЯ РОБОТИ DLL (АЛГОРИТМ RSA)\n";
    std::cout << "=================================================================\n\n";

    unsigned long long p0 = 74203, q0 = 74209;
    unsigned long long n0, e0, d0; 

    unsigned long long p1 = 82499, q1 = 82507;
    unsigned long long n1, e1, d1;

    if (!GenerateRSAKeyPair(p0, q0, n0, e0, d0)) {
        std::cerr << "[ПОМИЛКА] Не вдалося згенерувати ключi для першої пари!\n";
        return 1;
    }
    if (!GenerateRSAKeyPair(p1, q1, n1, e1, d1)) {
        std::cerr << "[ПОМИЛКА] Не вдалося згенерувати ключi для другої пари!\n";
        return 1;
    }

    std::cout << ">> Ключi Користувача 0 сформовано успiшно:\n"
        << "   Вiдкритий {e0, n0}: {" << e0 << ", " << n0 << "}\n"
        << "   Таємний   {d0, n0}: {" << d0 << ", " << n0 << "}\n\n";

    std::cout << ">> Ключi Користувача 1 сформовано успiшно:\n"
        << "   Вiдкритий {e1, n1}: {" << e1 << ", " << n1 << "}\n"
        << "   Таємний   {d1, n1}: {" << d1 << ", " << n1 << "}\n\n";

    std::vector<unsigned long long> t = { 987654321, 555444333, 1122334455, 2026, 7777777 };

    std::cout << "-----------------------------------------------------------------\n";
    std::cout << " ЗАПУСК ЦИКЛУ КРИПТОПЕРЕТВОРЕНЬ ЗА ЗАДАНИМ ЛАНЦЮЖКОМ:\n";
    std::cout << "-----------------------------------------------------------------\n";

    for (size_t i = 0; i < t.size(); ++i) {
        unsigned long long ti = t[i];
        std::cout << ">>> [ТЕСТ №" << i + 1 << "] Початкове вiдкрите дане (t[i]) = " << ti << "\n";

        unsigned long long e1t = RSACoreTransform(ti, e1, n1);
        std::cout << "   1. Зашифровано ключем {e1, n1} (e1t)       = " << e1t << "\n";

        unsigned long long d1e1t = RSACoreTransform(e1t, d1, n1);
        std::cout << "   2. Розшифровано ключем {d1, n1} (d1e1t)   = " << d1e1t << "\n";

        if (d1e1t != ti) {
            std::cerr << "   [КРИТИЧНА ПОМИЛКА] Невiдповiднiсть першого рiвня! Програму зупинено.\n";
            return -1;
        }

        unsigned long long e0d1e1t = RSACoreTransform(d1e1t, e0, n0);
        std::cout << "   3. Зашифровано ключем {e0, n0} (e0d1e1t)   = " << e0d1e1t << "\n";

        unsigned long long d0e0d1e1t = RSACoreTransform(e0d1e1t, d0, n0);
        std::cout << "   4. Розшифровано ключем {d0, n0} (d0e...)   = " << d0e0d1e1t << "\n";

        if (d0e0d1e1t != ti) {
            std::cerr << "   [КРИТИЧНА ПОМИЛКА] Невiдповiднiсть другого рiвня! Програму зупинено.\n";
            return -1;
        }

        std::cout << "   [СТАТУС]: Перевiрка успiшна! Данi iдентичнi.\n";
        std::cout << "-----------------------------------------------------------------\n";
    }

    std::cout << "\n[ВИСНОВОК]: Ланцюжок трансформацiй виконано без жодної помилки.\n";
    return 0;
}