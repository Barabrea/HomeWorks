#include <iostream>
#include <string>

struct Product
{
    std::string name;
    int quantity;
    double price;
};

// Стоимость позиции = цена * количество
double CalculateCost(Product product)
{
    return product.price * product.quantity;
}

// Статус наличия товара
std::string CheckStock(Product product)
{
    if (product.quantity == 0)
        return "Нет в наличии";
    else if (product.quantity < 5)
        return "Мало на складе";
    else
        return "В наличии";
}

// Скидка: от 5000 - 10%, от 1000 - 5%, иначе 0
double CalculateDiscount(double cost)
{
    if (cost >= 5000)
        return 0.10;
    else if (cost >= 1000)
        return 0.05;
    return 0;
}

// Итоговая сумма с учётом скидок
double CalculateTotal(Product products[], int size)
{
    if (size == 0)
        return 0;

    double total = 0;
    for (int i = 0; i < size; i++)
    {
        double cost = CalculateCost(products[i]);
        double discount = CalculateDiscount(cost);
        total += cost - discount;
    }
    return total;
}

int main()
{
    // CalculateTotal
    Product products[4] =
    {
        { "Ноутбук", 2, 35000 },
        { "Мышь", 5, 800 },
        { "Клавиатура", 8, 1500 },
        { "Монитор", 1, 12000 }
    };

    for (int i = 0; i < 4; i++)
    {
        std::cout << products[i].name << std::endl;
        std::cout << CheckStock(products[i]) << std::endl;
        std::cout << "Стоимость: " << CalculateCost(products[i]) << std::endl;
    }

    std::cout << "Итого: " << CalculateTotal(products, 4) << std::endl;

    return 0;
}