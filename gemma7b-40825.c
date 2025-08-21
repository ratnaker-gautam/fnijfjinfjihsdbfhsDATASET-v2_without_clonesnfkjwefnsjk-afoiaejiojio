//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store item information
struct item
{
    char name[20];
    float price;
    int quantity;
};

// Define a function to calculate total cost
float calculate_total_cost(struct item item, int quantity)
{
    return item.price * quantity;
}

// Define a function to display bill
void display_bill(struct item item, int quantity, float total_cost)
{
    printf("Item: %s\n", item.name);
    printf("Quantity: %d\n", quantity);
    printf("Price: %.2f\n", item.price);
    printf("Total Cost: %.2f\n", total_cost);
    printf("\n");
}

int main()
{
    // Create an array of items
    struct item items[] = {
        {"Coffee", 5.0, 2},
        {"Tea", 3.0, 3},
        {"Juice", 4.0, 1}
    };

    // Calculate the total cost for each item
    float total_cost = calculate_total_cost(items[0], items[0].quantity);
    display_bill(items[0], items[0].quantity, total_cost);

    total_cost = calculate_total_cost(items[1], items[1].quantity);
    display_bill(items[1], items[1].quantity, total_cost);

    total_cost = calculate_total_cost(items[2], items[2].quantity);
    display_bill(items[2], items[2].quantity, total_cost);

    // Calculate the total bill
    float total_bill = total_cost;

    // Display the total bill
    printf("Total Bill: %.2f\n", total_bill);

    return 0;
}