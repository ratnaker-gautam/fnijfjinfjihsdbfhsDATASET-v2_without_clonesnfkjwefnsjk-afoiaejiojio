//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_DESCRIPTION_LENGTH 255

typedef struct Item
{
    char name[MAX_ITEMS];
    int quantity;
    float price;
    char description[MAX_DESCRIPTION_LENGTH];
} Item;

Item items[MAX_ITEMS];

void initializeItems()
{
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        items[i].quantity = 0;
        items[i].price = 0.0f;
        items[i].description[0] = '\0';
    }
}

void addItem(char *name, int quantity, float price, char *description)
{
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].name[0] == '\0')
        {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            strcpy(items[i].description, description);
            return;
        }
    }

    printf("Error: Inventory is full!\n");
}

void updateItemQuantity(char *name, int quantity)
{
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found!\n");
}

void printItemInventory()
{
    printf("Inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].name[0] != '\0')
        {
            printf("%s: %d units, $%.2f, %s\n", items[i].name, items[i].quantity, items[i].price, items[i].description);
        }
    }
}

int main()
{
    initializeItems();

    addItem("Cogwheel of Doom", 10, 29.99, "A menacing cogwheel used to crush your dreams.");
    addItem("Electric Toaster", 5, 14.99, "A futuristic toaster that can toast your bread to oblivion.");
    addItem("Sling Shot", 2, 19.99, "A medieval weapon that can launch projectiles with great force.");
    addItem("Vacuum Cleaner", 3, 12.99, "A powerful vacuum cleaner that can suck up even the most stubborn dust.");

    updateItemQuantity("Cogwheel of Doom", 15);
    updateItemQuantity("Electric Toaster", 7);

    printItemInventory();

    return 0;
}