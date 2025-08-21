//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item
{
    char item_name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void add_item(char *name, int quantity, float price)
{
    int i = 0;
    for (; i < MAX_ITEMS && items[i].item_name[0] != '\0'; i++)
    {
        ;
    }

    strcpy(items[i].item_name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void update_item(char *name, int quantity)
{
    int i = 0;
    for (; i < MAX_ITEMS && items[i].item_name[0] != '\0'; i++)
    {
        if (strcmp(items[i].item_name, name) == 0)
        {
            items[i].quantity = quantity;
            break;
        }
    }
}

void remove_item(char *name)
{
    int i = 0;
    for (; i < MAX_ITEMS && items[i].item_name[0] != '\0'; i++)
    {
        if (strcmp(items[i].item_name, name) == 0)
        {
            items[i].item_name[0] = '\0';
            break;
        }
    }
}

int main()
{
    add_item("Apple", 10, 1.20);
    add_item("Banana", 20, 1.30);
    add_item("Orange", 30, 1.40);
    update_item("Banana", 25);
    remove_item("Orange");

    int i = 0;
    for (; items[i].item_name[0] != '\0'; i++)
    {
        printf("%s - %d - %.2f\n", items[i].item_name, items[i].quantity, items[i].price);
    }

    return 0;
}