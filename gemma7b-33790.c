//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int item_no, qty, total_items = 0, total_amount = 0;
    float item_price, total_tax = 0.0f;
    char customer_name[50];

    // Get customer name
    printf("Enter your name: ");
    scanf("%s", customer_name);

    // Loop to get items and their details
    while (1)
    {
        // Get item number, quantity, and price
        printf("Enter item number: ");
        scanf("%d", &item_no);

        printf("Enter item quantity: ");
        scanf("%d", &qty);

        printf("Enter item price: ");
        scanf("%f", &item_price);

        // Calculate item total cost
        int item_total_cost = qty * item_price;

        // Add item to total items and amount
        total_items++;
        total_amount += item_total_cost;

        // Check if customer wants to continue
        char continue_or_not;
        printf("Do you want to continue? (Y/N): ");
        scanf(" %c", &continue_or_not);

        if (continue_or_not == 'N')
            break;
    }

    // Calculate total tax
    total_tax = total_amount * 0.1f;

    // Calculate total amount due
    int total_due = total_amount + total_tax;

    // Print invoice
    printf("\n--------------------------------------------------------\n");
    printf("Customer Name: %s\n", customer_name);
    printf("Total Items: %d\n", total_items);
    printf("Total Amount: $%d\n", total_amount);
    printf("Total Tax: $%f\n", total_tax);
    printf("Total Due: $%d\n", total_due);
    printf("\nThank you for your purchase, %s!\n", customer_name);

    return 0;
}