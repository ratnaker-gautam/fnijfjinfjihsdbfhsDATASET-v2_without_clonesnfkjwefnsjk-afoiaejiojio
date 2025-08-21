//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NUM 100

typedef struct Item
{
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEM_NUM];

void displayItems()
{
    printf("-----------------------------------------------------------------------\n");
    printf("List of items:\n");
    for (int i = 0; i < MAX_ITEM_NUM; i++)
    {
        if (items[i].quantity > 0)
        {
            printf("Name: %s, Quantity: %d, Price: %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
    printf("-----------------------------------------------------------------------\n");
}

void addItem()
{
    Item newItem;
    printf("Enter item name: ");
    scanf("%s", newItem.name);
    printf("Enter item quantity: ");
    scanf("%d", &newItem.quantity);
    printf("Enter item price: ");
    scanf("%f", &newItem.price);

    for (int i = 0; i < MAX_ITEM_NUM; i++)
    {
        if (items[i].quantity == 0)
        {
            strcpy(items[i].name, newItem.name);
            items[i].quantity = newItem.quantity;
            items[i].price = newItem.price;
            return;
        }
    }

    printf("Error: item limit reached.\n");
}

void updateItemQuantity(char *name, int quantity)
{
    for (int i = 0; i < MAX_ITEM_NUM; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: item not found.\n");
}

void deleteItem(char *name)
{
    for (int i = 0; i < MAX_ITEM_NUM; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            items[i].quantity = 0;
            return;
        }
    }

    printf("Error: item not found.\n");
}

int main()
{
    displayItems();
    addItem();
    displayItems();
    updateItemQuantity("Item 1", 10);
    displayItems();
    deleteItem("Item 1");
    displayItems();

    return 0;
}