//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: minimalist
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
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].quantity == 0)
        {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Inventory is full.\n");
}

void showItems()
{
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].quantity > 0)
        {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main()
{
    addItem("Acetaminophen", 20, 1.2);
    addItem("Ibuprofen", 10, 1.5);
    addItem("Tylenol", 15, 1.3);

    showItems();

    return 0;
}