#include <iostream>

int a = 78;
double b = 676767;
float c = 5.2;

int main()
{
    int* pa = &a;
    double* pb = &b;
    float* pc = &c;

    std::cout << "Размеры переменных:" << std::endl;
    std::cout << "int a:    " << sizeof(a) << " байт" << std::endl;
    std::cout << "double b: " << sizeof(b) << " байт" << std::endl;
    std::cout << "float c:  " << sizeof(c) << " байт" << std::endl;

    std::cout << "Размеры указателей:" << std::endl;
    std::cout << "int* pa:    " << sizeof(pa) << " байт" << std::endl;
    std::cout << "double* pb: " << sizeof(pb) << " байт" << std::endl;
    std::cout << "float* pc:  " << sizeof(pc) << " байт" << std::endl;

    return 0;
}