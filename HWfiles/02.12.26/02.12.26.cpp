#include <iostream>

class BankAccount
{
private:
    int balance;

public:
    BankAccount(int balance)
    {
        this->balance = balance;
    }

    int GetBalance()
    {
        return balance;
    }

    void Deposit(int amount)
    {
        if (amount > 0)
            balance += amount;
    }

    bool Withdraw(int amount)
    {
        if (amount <= 0 || amount > balance)
            return false;

        balance -= amount;
        return true;
    }
};

class TransferService
{
public:
    bool Transfer(BankAccount& sender, BankAccount& receiver, int amount)
    {
        if (!sender.Withdraw(amount))
            return false;

        receiver.Deposit(amount);

        return true;
    }
};

void TestSuccessfulTransfer()
{
    BankAccount sender(1000);
    BankAccount receiver(500);
    TransferService service;

    bool result = service.Transfer(sender, receiver, 300);

    if (result == true && sender.GetBalance() == 700 && receiver.GetBalance() == 800)
        std::cout << "Тест 1: PASS" << std::endl;
    else
        std::cout << "Тест 1: FAIL" << std::endl;
}

void TestNotEnoughMoney()
{
    BankAccount sender(1000);
    BankAccount receiver(500);
    TransferService service;

    bool result = service.Transfer(sender, receiver, 1500);

    if (result == false && sender.GetBalance() == 1000 && receiver.GetBalance() == 500)
        std::cout << "Тест 2: PASS" << std::endl;
    else
        std::cout << "Тест 2: FAIL" << std::endl;
}

void TestWrongAmount()
{
    BankAccount sender(1000);
    BankAccount receiver(500);
    TransferService service;

    bool result = service.Transfer(sender, receiver, -200);

    if (result == false && sender.GetBalance() == 1000 && receiver.GetBalance() == 500)
        std::cout << "Тест 3: PASS" << std::endl;
    else
        std::cout << "Тест 3: FAIL" << std::endl;
}

int main()
{
    BankAccount sender(1000);
    BankAccount receiver(500);

    TransferService service;

    TestSuccessfulTransfer();
    TestNotEnoughMoney();
    TestWrongAmount();

    service.Transfer(sender, receiver, 300);

    std::cout << sender.GetBalance() << std::endl;
    std::cout << receiver.GetBalance() << std::endl;

    return 0;
}