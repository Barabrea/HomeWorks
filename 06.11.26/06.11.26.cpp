#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main()
{
    srand(time(0));   // рандомизация

    int arr[10] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    cout << "До: ";
    for (int i = 0; i < 10; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;

    for (int i = 0; i < 10; i++)
    {
        int a = rand() % 10;   // случайный индекс 0-9
        int b = rand() % 10;

        int temp = arr[a];
        arr[a] = arr[b];
        arr[b] = temp;
    }

    cout << "После: ";
    for (int i = 0; i < 10; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}