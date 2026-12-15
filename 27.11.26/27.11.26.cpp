#include <iostream>

int main()
{
    int personalBalance = 5000;
    int workBalance = 12000;
    int* activeContext = nullptr;

    // 1
    if (activeContext == nullptr)
    {
        std::cout << "Контекст не выбран" << std::endl;
    }

    // 2
    activeContext = &personalBalance;
    std::cout << "Адрес личного аккаунта: " << activeContext << std::endl;
    *activeContext = *activeContext - 1500;
    std::cout << "Личный баланс после списания: " << *activeContext << std::endl;

    // 3
    activeContext = &workBalance;
    *activeContext = *activeContext + 3000;
    std::cout << "Рабочий баланс после начисления: " << *activeContext << std::endl;

    // 4
    int* auditPtr = &personalBalance;

    if (activeContext == auditPtr)
    {
        std::cout << "Адреса одинаковые" << std::endl;
    }
    else
    {
        std::cout << "Адреса разные" << std::endl;
    }

    if (*activeContext == *auditPtr)
    {
        std::cout << "Балансы одинаковые" << std::endl;
    }
    else
    {
        std::cout << "Балансы разные" << std::endl;
    }

    // 5
    activeContext = nullptr;

    std::cout << "Итого личный счёт: " << personalBalance << std::endl;
    std::cout << "Итого рабочий счёт: " << workBalance << std::endl;

    return 0;
}