//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, item_no, quantity, total_amount = 0;
    float item_price;
    char item_name[50];

    // Display menu
    printf("Welcome to ABC Cafe!\n");
    printf("Please select an option:\n");
    printf("1. View Menu\n");
    printf("2. Place Order\n");
    printf("3. View Order History\n");
    printf("Enter your choice:");

    // Get the user's choice
    scanf("%d", &choice);

    // Process the user's choice
    switch (choice)
    {
        case 1:
            // Display the menu
            printf("Here is our menu:\n");
            printf("Item No. | Item Name | Price\n");
            printf("---------------------------\n");
            for (item_no = 1; item_no <= 5; item_no++)
            {
                printf("%d | %s | %.2f\n", item_no, item_name[item_no], item_price);
            }
            break;
        case 2:
            // Get the item number, quantity, and price
            printf("Enter the item number:");
            scanf("%d", &item_no);
            printf("Enter the quantity:");
            scanf("%d", &quantity);
            printf("Enter the item price:");
            scanf("%f", &item_price);

            // Calculate the total amount
            total_amount = quantity * item_price;

            // Display the order confirmation
            printf("Your order has been placed.\n");
            printf("Item Name: %s\n", item_name[item_no]);
            printf("Quantity: %d\n", quantity);
            printf("Price: %.2f\n", item_price);
            printf("Total Amount: %.2f\n", total_amount);
            break;
        case 3:
            // Display the order history
            printf("Here is your order history:\n");
            for (item_no = 1; item_no <= 5; item_no++)
            {
                printf("Item Name: %s\n", item_name[item_no]);
                printf("Quantity: %d\n", quantity);
                printf("Price: %.2f\n", item_price);
                printf("Total Amount: %.2f\n", total_amount);
                printf("---------------------------\n");
            }
            break;
        default:
            // Invalid choice
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}