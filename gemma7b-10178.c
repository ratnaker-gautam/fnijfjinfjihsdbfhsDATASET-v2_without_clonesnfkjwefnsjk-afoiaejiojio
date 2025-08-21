//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int item_no, quantity, total_items = 0, total_amount = 0;
    char item_name[20];

    // Create a loop to continue adding items until the customer is finished
    while (1)
    {
        // Get the item name, number, and quantity
        printf("Enter item name: ");
        scanf("%s", item_name);

        printf("Enter item number: ");
        scanf("%d", &item_no);

        printf("Enter quantity: ");
        scanf("%d", &quantity);

        // Calculate the total cost of the item
        int item_cost = quantity * 10;

        // Add the item to the total items and amount
        total_items++;
        total_amount += item_cost;

        // Check if the customer wants to continue adding items
        char continue_adding;
        printf("Do you want to continue adding items? (Y/N): ");
        scanf("%c", &continue_adding);

        // If the customer does not want to continue, break out of the loop
        if (continue_adding == 'N')
        {
            break;
        }
    }

    // Calculate the total tax and amount due
    int tax = total_amount * 0.1;
    int total_amount_due = total_amount + tax;

    // Print the receipt
    printf("--------------------------------------------------------\n");
    printf("C Cafe Receipt\n");
    printf("--------------------------------------------------------\n");
    printf("Total items: %d\n", total_items);
    printf("Total amount: $%d\n", total_amount);
    printf("Tax: $%d\n", tax);
    printf("Total amount due: $%d\n", total_amount_due);
    printf("--------------------------------------------------------\n");
    printf("Thank you for your order! Please pay the total amount due.\n");
    printf("--------------------------------------------------------\n");

    return 0;
}