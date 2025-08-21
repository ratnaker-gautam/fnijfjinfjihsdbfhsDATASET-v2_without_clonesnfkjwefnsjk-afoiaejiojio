//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NUMBER 10

typedef struct Item
{
    char name[50];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEM_NUMBER];

void addItem(char* name, float price, int quantity)
{
    for(int i = 0; i < MAX_ITEM_NUMBER; i++)
    {
        if(items[i].name[0] == '\0')
        {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item list is full.\n");
}

void displayItems()
{
    printf("Items:\n");
    for(int i = 0; i < MAX_ITEM_NUMBER; i++)
    {
        if(items[i].name[0] != '\0')
        {
            printf("%s - %.2f (Q: %d)\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

int main()
{
    addItem("Coffee", 3.50, 10);
    addItem("Tea", 2.00, 8);
    addItem("Juice", 1.50, 12);

    displayItems();

    return 0;
}