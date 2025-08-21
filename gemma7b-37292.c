//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item
{
    char name[20];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEMS];

void addItem(char name, float price, int quantity)
{
    for (int i = 0; i < MAX_ITEMS; i++)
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

float calculateTotal()
{
    float total = 0;
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        total += items[i].price * items[i].quantity;
    }

    return total;
}

void printReceipt()
{
    printf("************************************\n");
    printf("C Cafe Receipt\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        printf("%s - %d @ %f\n", items[i].name, items[i].quantity, items[i].price);
    }
    printf("\nTotal: $%.2f\n", calculateTotal());
    printf("Thank you for your visit!\n");
    printf("************************************\n");
}

int main()
{
    addItem("Coffee", 2.50, 3);
    addItem("Tea", 1.50, 2);
    addItem("Juice", 1.20, 1);

    printReceipt();

    return 0;
}