#include <iostream>
#include <cmath>
#include <windows.h>

const double ETALON = 100.0;
const double DOPUSK = 0.5;

bool Valid(double length)
{
    return fabs(length - ETALON) <= DOPUSK;
}

double CalculateAverage(double sum, int count)
{
    if (count == 0)
    {
        return 0;
    }
    return sum / count;
}

void Print(int total, int good, int bad, double average)
{
    std::cout << "\n===== Итоговый отчёт =====" << std::endl;
    std::cout << "Общее число проверенных изделий: " << total << std::endl;
    std::cout << "Количество годных деталей: " << good << std::endl;
    std::cout << "Количество брака: " << bad << std::endl;
    std::cout << "Средняя длина годных изделий: " << average << " мм" << std::endl;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int total;
    std::cout << "Введите количество деталей в партии: ";
    std::cin >> total;

    int good = 0;
    int bad = 0;
    double sumGood = 0;

    for (int i = 1; i <= total; i++)
    {
        double length;
        std::cout << "Длина детали " << i << " (мм): ";
        std::cin >> length;

        if (Valid(length))
        {
            good++;
            sumGood += length;
        }
        else
        {
            bad++;
        }
    }

    double average = CalculateAverage(sumGood, good);
    Print(total, good, bad, average);

    return 0;
}