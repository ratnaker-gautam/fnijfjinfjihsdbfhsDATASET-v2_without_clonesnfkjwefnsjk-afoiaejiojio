//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define a structure to store item information
    typedef struct Item
    {
        char name[20];
        int price;
        int quantity;
    } Item;

    // Create an array of items
    Item items[] = {
        {"Coffee", 50, 10},
        {"Tea", 40, 8},
        {"Juice", 30, 6},
        {"Smoothie", 60, 4}
    };

    // Define a function to calculate the total cost of an order
    int calculateTotalCost(Item *items, int numItems)
    {
        int totalCost = 0;
        for (int i = 0; i < numItems; i++)
        {
            totalCost += items[i].price * items[i].quantity;
        }
        return totalCost;
    }

    // Get the customer's name and order items
    char customerName[20];
    printf("Enter your name: ");
    scanf("%s", customerName);

    int numItems;
    printf("Enter the number of items you want to order: ");
    scanf("%d", &numItems);

    // Create an array of item quantities
    int itemQuantities[numItems];
    printf("Enter the quantity of each item: ");
    for (int i = 0; i < numItems; i++)
    {
        scanf("%d", &itemQuantities[i]);
    }

    // Calculate the total cost of the order
    int totalCost = calculateTotalCost(items, numItems);

    // Print the order details
    printf("**Order Details:**\n");
    printf("Customer Name: %s\n", customerName);
    printf("Number of Items: %d\n", numItems);
    printf("Item Quantities: ");
    for (int i = 0; i < numItems; i++)
    {
        printf("%d ", itemQuantities[i]);
    }
    printf("\nTotal Cost: %d\n", totalCost);

    // Prompt the customer to pay
    printf("Please pay the total cost: ");
    int payment = 0;
    scanf("%d", &payment);

    // Check if the payment is sufficient
    if (payment < totalCost)
    {
        printf("Insufficient payment.\n");
    }
    else
    {
        printf("Thank you for your order, %s.\n", customerName);
    }

    return 0;
}