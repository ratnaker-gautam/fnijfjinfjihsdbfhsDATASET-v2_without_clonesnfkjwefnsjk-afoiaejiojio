//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the store
#define MAX_ITEMS 100

// Define the structure of an item
typedef struct Item
{
    char name[50];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the store
void addItem(char name, int quantity, float price)
{
    // Iterate over the array of items to find an empty slot
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].quantity == 0)
        {
            // Copy the item information into the array slot
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If no empty slot is found, print an error message
    printf("Error: The store is full.\n");
}

// Function to update the quantity of an item
void updateQuantity(char name, int newQuantity)
{
    // Iterate over the array of items to find the item
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            // Update the item quantity
            items[i].quantity = newQuantity;
            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: Item not found.\n");
}

// Function to calculate the total cost of an item
float calculateTotalCost(char name)
{
    // Iterate over the array of items to find the item
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            // Calculate the total cost of the item
            return items[i].quantity * items[i].price;
        }
    }

    // If the item is not found, return -1
    return -1;
}

// Main function
int main()
{
    // Add items to the store
    addItem("Apple", 10, 1.20);
    addItem("Banana", 5, 0.80);
    addItem("Orange", 7, 0.90);

    // Update the quantity of an item
    updateQuantity("Banana", 8);

    // Calculate the total cost of an item
    float totalCost = calculateTotalCost("Apple");

    // Print the total cost of the item
    printf("Total cost of Apple: %f\n", totalCost);

    return 0;
}