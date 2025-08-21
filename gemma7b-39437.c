//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item
{
    char item_name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void insert_item(Item item)
{
    int i = 0;
    for (; i < MAX_ITEMS && items[i].item_name[0] != '\0'; i++)
    {
        ;
    }
    items[i] = item;
}

void search_item(char item_name[])
{
    int i = 0;
    for (; items[i].item_name[0] != '\0'; i++)
    {
        if (strcmp(items[i].item_name, item_name) == 0)
        {
            printf("Item name: %s\n", items[i].item_name);
            printf("Quantity: %d\n", items[i].quantity);
            printf("Price: %.2f\n", items[i].price);
            return;
        }
    }
    printf("Item not found.\n");
}

void update_item(char item_name[], int quantity, float price)
{
    int i = 0;
    for (; items[i].item_name[0] != '\0'; i++)
    {
        if (strcmp(items[i].item_name, item_name) == 0)
        {
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Item not found.\n");
}

void delete_item(char item_name[])
{
    int i = 0;
    for (; items[i].item_name[0] != '\0'; i++)
    {
        if (strcmp(items[i].item_name, item_name) == 0)
        {
            items[i].item_name[0] = '\0';
            items[i].quantity = 0;
            items[i].price = 0.0f;
            return;
        }
    }
    printf("Item not found.\n");
}

int main()
{
    Item item1 = {"Apple", 10, 1.20f};
    insert_item(item1);

    Item item2 = {"Banana", 5, 1.50f};
    insert_item(item2);

    search_item("Apple");
    update_item("Banana", 12, 1.60f);
    delete_item("Banana");

    return 0;
}