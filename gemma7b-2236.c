//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store medical store items
typedef struct Item
{
    char name[50];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[100];

// Function to add an item to the store
void addItem(char name, int quantity, float price)
{
    for (int i = 0; i < 100; i++)
    {
        if (items[i].name[0] == '\0')
        {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If no empty slot is found, expand the array
    printf("Error: Inventory full!\n");
}

// Function to update the quantity of an item
void updateQuantity(char name, int newQuantity)
{
    for (int i = 0; i < 100; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            items[i].quantity = newQuantity;
            return;
        }
    }

    // Item not found
    printf("Error: Item not found.\n");
}

// Function to display all items
void displayItems()
{
    for (int i = 0; i < 100; i++)
    {
        if (items[i].name[0] != '\0')
        {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main()
{
    // Add items to the store
    addItem("Acetaminophen", 100, 2.50);
    addItem("Ibuprofen", 50, 3.25);
    addItem("Tylenol", 75, 2.25);

    // Update the quantity of Acetaminophen
    updateQuantity("Acetaminophen", 150);

    // Display all items
    displayItems();

    return 0;
}