//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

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
    for (i = 0; items[i].name[0] != '\0'; i++)
    {
        if (items[i].name[0] == '\0')
        {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
}

void updateItemQuantity(char name, int quantity)
{
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void displayItems()
{
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++)
    {
        printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main()
{
    addItem("Apple", 10, 1.20);
    addItem("Orange", 15, 1.50);
    addItem("Banana", 20, 1.80);

    updateItemQuantity("Apple", 12);

    displayItems();

    return 0;
}