//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: brave
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define a structure to store item information
    struct item
    {
        char name[50];
        float price;
        int quantity;
    };

    // Create an array of items
    struct item items[] =
    {
        {"Coffee", 2.50, 10},
        {"Tea", 3.00, 8},
        {"Juice", 2.00, 12},
        {"Smoothie", 4.00, 6}
    };

    // Define a function to calculate the total cost of an item
    float calculate_total_cost(struct item item)
    {
        return item.price * item.quantity;
    }

    // Define a function to print the bill
    void print_bill(struct item items[], int num_items)
    {
        printf("-----------------------------------\n");
        printf("C Cafe Billing System\n");
        printf("-----------------------------------\n");

        for (int i = 0; i < num_items; i++)
        {
            printf("%s: %d @ $%.2f = $%.2f\n", items[i].name, items[i].quantity, items[i].price, calculate_total_cost(items[i]));
        }

        printf("Total Cost: $%.2f\n", calculate_total_cost(items[0]) + calculate_total_cost(items[1]) + calculate_total_cost(items[2]) + calculate_total_cost(items[3]));

        printf("Thank you for your visit to the C Cafe!\n");
        printf("-----------------------------------\n");
    }

    // Get the number of items
    int num_items = sizeof(items) / sizeof(struct item);

    // Print the bill
    print_bill(items, num_items);

    return 0;
}