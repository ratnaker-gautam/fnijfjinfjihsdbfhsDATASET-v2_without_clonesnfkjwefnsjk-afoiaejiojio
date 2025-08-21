//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct Item
{
    char name[20];
    float price;
    int quantity;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the array
void add_item(char* name, float price, int quantity)
{
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].name[0] == '\0')
        {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    // If the array is full, print an error message
    printf("Error: the array is full.\n");
}

// Function to calculate the total cost of an order
float calculate_total_cost(int num_items)
{
    int i = 0;
    float total_cost = 0.0f;
    for (i = 0; i < num_items; i++)
    {
        total_cost += items[i].price * items[i].quantity;
    }

    return total_cost;
}

// Function to print the order
void print_order(int num_items)
{
    int i = 0;
    for (i = 0; i < num_items; i++)
    {
        printf("%s: %d @ %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }

    printf("Total cost: %.2f\n", calculate_total_cost(num_items));
}

int main()
{
    // Add some items to the array
    add_item("Coffee", 2.50f, 2);
    add_item("Tea", 3.00f, 1);
    add_item("Juice", 2.00f, 3);

    // Print the order
    print_order(3);

    return 0;
}