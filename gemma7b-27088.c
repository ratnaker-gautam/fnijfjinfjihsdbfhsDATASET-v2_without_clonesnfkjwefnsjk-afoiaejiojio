//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store medical store items
typedef struct Item
{
    char name[20];
    int quantity;
    float price;
} Item;

// Define a function to add an item to the store
void addItem(Item *item)
{
    printf("Enter item name: ");
    scanf("%s", item->name);

    printf("Enter item quantity: ");
    scanf("%d", &item->quantity);

    printf("Enter item price: ");
    scanf("%f", &item->price);
}

// Define a function to display all items in the store
void displayItems(Item *items, int numItems)
{
    for (int i = 0; i < numItems; i++)
    {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

// Define a function to find an item in the store
Item *findItem(Item *items, int numItems, char *name)
{
    for (int i = 0; i < numItems; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            return &items[i];
        }
    }

    return NULL;
}

// Define a function to update an item's quantity
void updateQuantity(Item *item, int newQuantity)
{
    item->quantity = newQuantity;
}

// Define a function to update an item's price
void updatePrice(Item *item, float newPrice)
{
    item->price = newPrice;
}

int main()
{
    // Create an array of items
    Item items[] = {{"Acetaminophen", 100, 2.50}, {"Ibuprofen", 50, 3.00}, {"Tylenol", 75, 2.25}};
    int numItems = 3;

    // Display all items in the store
    displayItems(items, numItems);

    // Find an item in the store
    Item *item = findItem(items, numItems, "Tylenol");

    // If item is found, update its quantity
    if (item)
    {
        updateQuantity(item, 125);
    }

    // Display all items in the store again
    displayItems(items, numItems);

    return 0;
}