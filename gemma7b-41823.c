//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item
{
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name, int quantity, float price)
{
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++)
    {
        ;
    }

    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void printItems()
{
    int i = 0;
    for (; items[i].name[0] != '\0'; i++)
    {
        printf("%s: %d @ %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int calculateTotal(int items_count)
{
    int i = 0;
    int total = 0;
    for (; i < items_count && items[i].name[0] != '\0'; i++)
    {
        total += items[i].quantity * items[i].price;
    }

    return total;
}

int main()
{
    addItem("Ale", 5, 2.5);
    addItem("Bread", 2, 1.5);
    addItem("Fish", 3, 3.0);

    printItems();

    int total = calculateTotal(3);
    printf("Total: %.2f\n", total);

    return 0;
}