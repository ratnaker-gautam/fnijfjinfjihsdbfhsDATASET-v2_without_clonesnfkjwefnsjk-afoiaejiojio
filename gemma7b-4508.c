//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: automated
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
    for (; items[i].name[0] != '\0'; i++)
    {
        // Find empty slot
    }
    strcpy(items[i].name, item.name);
    items[i].quantity = item.quantity;
    items[i].price = item.price;
}

void updateItemQuantity(char *name, int quantity)
{
    int i = 0;
    for (; items[i].name[0] != '\0'; i++)
    {
        // Find item
        if (strcmp(items[i].name, name) == 0)
        {
            items[i].quantity = quantity;
            return;
        }
    }
    // Item not found
    return;
}

void displayItems()
{
    int i = 0;
    for (; items[i].name[0] != '\0'; i++)
    {
        // Print item information
        printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main()
{
    Item item1 = {"Acetaminophen", 100, 2.50};
    addItem(item1);

    Item item2 = {"Ibuprofen", 50, 3.00};
    addItem(item2);

    updateItemQuantity("Acetaminophen", 200);

    displayItems();

    return 0;
}