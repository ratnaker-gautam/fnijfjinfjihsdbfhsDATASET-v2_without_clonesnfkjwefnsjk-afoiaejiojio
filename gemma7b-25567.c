//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int item_no, qty, total_items = 0, total_price = 0;
    float price;

    // Create a loop to continue taking orders until the customer is finished
    while (1)
    {
        // Get the item number, quantity, and price
        printf("Enter item number: ");
        scanf("%d", &item_no);

        printf("Enter quantity: ");
        scanf("%d", &qty);

        printf("Enter price: ");
        scanf("%f", &price);

        // Calculate the total cost of the item
        float total_cost = price * qty;

        // Add the item to the total items and total price
        total_items++;
        total_price += total_cost;

        // Check if the customer is finished ordering
        printf("Are you finished ordering? (Y/N): ");
        char finished;
        scanf("%c", &finished);

        // If the customer is finished ordering, break out of the loop
        if (finished == 'Y')
        {
            break;
        }
    }

    // Print the total items and total price
    printf("Total items: %d\n", total_items);
    printf("Total price: $%.2f\n", total_price);

    // Calculate the tax and total amount due
    float tax = 0.08 * total_price;
    float total_amount_due = total_price + tax;

    // Print the tax and total amount due
    printf("Tax: $%.2f\n", tax);
    printf("Total amount due: $%.2f\n", total_amount_due);

    // Prompt the customer to pay
    printf("Please pay the total amount due: $%.2f\n", total_amount_due);

    // Wait for the customer to pay
    pause();

    // Thank the customer for their business
    printf("Thank you for your business!\n");

    return 0;
}