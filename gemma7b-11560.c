//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: immersive
#include <stdio.h>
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
void add_item(char name, float price, int quantity)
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
    printf("Error: The array is full.\n");
}

// Function to remove an item from the array
void remove_item(char name)
{
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            items[i].name[0] = '\0';
            items[i].price = 0.0;
            items[i].quantity = 0;
            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: The item is not found.\n");
}

// Function to calculate the total cost of an order
float calculate_total_cost()
{
    int i = 0;
    float total_cost = 0.0;
    for (i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].name[0] != '\0')
        {
            total_cost += items[i].price * items[i].quantity;
        }
    }

    return total_cost;
}

// Function to print the order
void print_order()
{
    int i = 0;
    printf("Order:\n");
    for (i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].name[0] != '\0')
        {
            printf("%s: %d @ %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }

    printf("Total cost: %.2f\n", calculate_total_cost());
}

int main()
{
    // Add some items to the array
    add_item("Coffee", 2.50, 3);
    add_item("Tea", 3.00, 2);
    add_item("Juice", 2.00, 1);

    // Print the order
    print_order();

    // Remove an item from the array
    remove_item("Tea");

    // Print the order after removing the item
    print_order();

    return 0;
}