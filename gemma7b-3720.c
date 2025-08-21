//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    // Define a structure to store customer information
    struct customer
    {
        char name[50];
        char address[100];
        char phone[20];
    };

    // Create a customer structure
    struct customer customer1;

    // Get customer information
    printf("Enter your name: ");
    scanf("%s", customer1.name);

    printf("Enter your address: ");
    scanf("%s", customer1.address);

    printf("Enter your phone number: ");
    scanf("%s", customer1.phone);

    // Print customer information
    printf("Name: %s\n", customer1.name);

    printf("Address: %s\n", customer1.address);

    printf("Phone number: %s\n", customer1.phone);

    // Define a function to calculate the total cost of the order
    int calculateTotalCost(int items, float pricePerItem)
    {
        return items * pricePerItem;
    }

    // Get the number of items ordered
    int numItems;

    printf("Enter the number of items you ordered: ");
    scanf("%d", &numItems);

    // Get the price per item
    float pricePerItem;

    printf("Enter the price per item: ");
    scanf("%f", &pricePerItem);

    // Calculate the total cost of the order
    int totalCost = calculateTotalCost(numItems, pricePerItem);

    // Print the total cost of the order
    printf("Total cost: %d\n", totalCost);

    // Generate a bill
    printf("-------------------------------------------------------\n");
    printf("Customer Information:\n");
    printf("Name: %s\n", customer1.name);
    printf("Address: %s\n", customer1.address);
    printf("Phone number: %s\n", customer1.phone);

    printf("Order Information:\n");
    printf("Number of items: %d\n", numItems);
    printf("Price per item: %f\n", pricePerItem);
    printf("Total cost: %d\n", totalCost);

    printf("-------------------------------------------------------\n");

    // Print a thank you message
    printf("Thank you for your business!\n");
}