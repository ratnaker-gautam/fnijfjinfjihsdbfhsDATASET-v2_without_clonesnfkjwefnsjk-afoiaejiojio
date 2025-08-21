//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCTS 10

struct product
{
    char name[20];
    int quantity;
    float price;
};

struct product products[MAX_PRODUCTS];

void displayProducts()
{
    printf("Products:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++)
    {
        if (products[i].quantity > 0)
        {
            printf("%s - %d - %.2f\n", products[i].name, products[i].quantity, products[i].price);
        }
    }
}

void addProduct(char name[], int quantity, float price)
{
    for (int i = 0; i < MAX_PRODUCTS; i++)
    {
        if (products[i].quantity == 0)
        {
            strcpy(products[i].name, name);
            products[i].quantity = quantity;
            products[i].price = price;
            return;
        }
    }

    printf("Error: No more products can be added.\n");
}

void updateQuantity(char name, int quantity)
{
    for (int i = 0; i < MAX_PRODUCTS; i++)
    {
        if (strcmp(products[i].name, name) == 0)
        {
            products[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Product not found.\n");
}

int main()
{
    addProduct("Panadol", 20, 2.50);
    addProduct("Tylenol", 10, 3.00);
    addProduct("Ibuprofen", 15, 2.75);

    updateQuantity("Panadol", 25);

    displayProducts();

    return 0;
}