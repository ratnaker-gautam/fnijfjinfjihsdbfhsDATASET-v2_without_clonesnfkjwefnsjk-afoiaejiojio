//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item
{
    char name[20];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name, int quantity, double price)
{
    int i = 0;
    for (i = 0; i < MAX_ITEMS && items[i].name[0] != '\0'; i++)
    {
        ;
    }

    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

double calculateTotal(int items_count)
{
    double total = 0.0;
    int i = 0;
    for (i = 0; i < items_count; i++)
    {
        total += items[i].quantity * items[i].price;
    }

    return total;
}

int main()
{
    addItem("Coffee", 10, 2.0);
    addItem("Tea", 8, 1.5);
    addItem("Juice", 6, 1.2);

    int items_count = 3;
    double total = calculateTotal(items_count);

    printf("Total: %.2lf", total);

    return 0;
}