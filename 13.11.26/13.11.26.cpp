#include <iostream>
#include <windows.h>
using namespace std;

int main()
{
    SetConsoleCP(1251); // кста так лучше помогает чем ru на заметку хотя мб вы и так знали но всё же
    SetConsoleOutputCP(1251);

    char str[100];

    cout << "Введите строку: ";
    cin.getline(str, 100);

    int count = 0;
    while (str[count] != '\0')
    {
        count++;
    }

    cout << "Количество символов: " << count << endl;
    cout << "В обратном порядке: ";

    for (int i = count - 1; i >= 0; i--)
    {
        cout << str[i];
    }
    cout << endl;

    return 0;
}