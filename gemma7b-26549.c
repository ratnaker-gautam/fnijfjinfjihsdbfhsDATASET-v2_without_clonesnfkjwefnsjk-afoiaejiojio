//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NUM 10

typedef struct Item
{
    char name[50];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEM_NUM];

void addItem(char name[], float price, int quantity)
{
    for (int i = 0; i < MAX_ITEM_NUM; i++)
    {
        if (items[i].name[0] == '\0')
        {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

float calculateTotal(int numItems)
{
    float total = 0.0f;
    for (int i = 0; i < numItems; i++)
    {
        total += items[i].price * items[i].quantity;
    }

    return total;
}

int main()
{
    addItem("Coffee", 2.50f, 3);
    addItem("Tea", 2.20f, 2);
    addItem("Juice", 2.00f, 1);

    int numItems = 3;
    float total = calculateTotal(numItems);

    printf("Total: $%.2f\n", total);

    return 0;
}