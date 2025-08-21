//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item
{
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item)
{
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++)
    {
        ;
    }
    items[i] = item;
}

void printItems()
{
    int i = 0;
    for (; items[i].name[0] != '\0'; i++)
    {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int calculateTotal(int quantity, float price)
{
    return quantity * price;
}

int main()
{
    Item item1 = {"Coffee", 5, 2.50};
    addItem(item1);

    Item item2 = {"Tea", 3, 1.20};
    addItem(item2);

    printItems();

    int total = calculateTotal(item1.quantity, item1.price);
    printf("Total: %d", total);

    return 0;
}