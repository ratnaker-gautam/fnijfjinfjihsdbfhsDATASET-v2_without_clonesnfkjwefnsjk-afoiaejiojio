//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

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
    for (; i < MAX_ITEMS; i++)
    {
        if (items[i].name[0] == '\0')
        {
            items[i] = item;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
}

void printItems()
{
    int i = 0;
    for (; i < MAX_ITEMS; i++)
    {
        if (items[i].name[0] != '\0')
        {
            printf("%s - %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main()
{
    Item item1 = {"Coffee", 5, 2.50};
    addItem(item1);

    Item item2 = {"Tea", 3, 1.75};
    addItem(item2);

    Item item3 = {"Juice", 2, 1.25};
    addItem(item3);

    printItems();

    return 0;
}