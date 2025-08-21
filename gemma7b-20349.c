//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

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
    for (i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].name[0] == '\0')
        {
            items[i] = item;
            break;
        }
    }
}

void updateItemQuantity(char name, int quantity)
{
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            items[i].quantity = quantity;
            break;
        }
    }
}

void printItems()
{
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].name[0] != '\0')
        {
            printf("%s: %d, %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main()
{
    Item item1 = {"Item 1", 10, 10.0};
    addItem(item1);

    Item item2 = {"Item 2", 5, 20.0};
    addItem(item2);

    updateItemQuantity("Item 1", 15);

    printItems();

    return 0;
}