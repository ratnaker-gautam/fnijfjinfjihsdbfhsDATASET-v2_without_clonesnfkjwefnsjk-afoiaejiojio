//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int item_id, item_quantity, total_items = 0, total_amount = 0;
    char item_name[20];

    // Create a loop to get items until the customer is finished
    while (1)
    {
        printf("Enter item ID: ");
        scanf("%d", &item_id);

        if (item_id == 0)
        {
            break;
        }

        printf("Enter item name: ");
        scanf("%s", item_name);

        printf("Enter item quantity: ");
        scanf("%d", &item_quantity);

        // Calculate the total number of items and the total amount
        total_items++;
        total_amount += item_quantity * getItemPrice(item_id);

        // Print a confirmation message
        printf("Item added to cart.\n");
    }

    // Calculate the total cost of the order
    int total_cost = total_amount + 10;

    // Print the order summary
    printf("Order Summary:\n");
    printf("Total items: %d\n", total_items);
    printf("Total amount: $%d\n", total_amount);
    printf("Total cost: $%d\n", total_cost);

    // Prompt the customer to pay
    printf("Please pay $%d.\n", total_cost);

    // Wait for the customer to pay
    pause();

    // Thank the customer for their business
    printf("Thank you for your business, %s.\n", item_name);

    return 0;
}

int getItemPrice(int item_id)
{
    // Return the price of the item with the specified ID
    switch (item_id)
    {
        case 1:
            return 5;
        case 2:
            return 7;
        case 3:
            return 9;
        default:
            return 0;
    }
}