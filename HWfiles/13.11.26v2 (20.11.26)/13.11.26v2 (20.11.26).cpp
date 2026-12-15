#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

string ReadAndReverse()
{
    string str;
    cout << "Введите строку: ";
    getline(cin, str);

    string result = "";
    for (int i = str.length() - 1; i >= 0; i--)
    {
        result += str[i];
    }

    return result;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string reversed = ReadAndReverse();
    cout << "В обратном порядке: " << reversed << endl;

    return 0;
}