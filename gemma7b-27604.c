//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, item_num, qty, total_items = 0, total_amount = 0;
    char item_name[20];

    printf("Welcome to Caffeinated Delights!\n");

    // Loop until the customer chooses to exit
    while (1)
    {
        // Display the menu
        printf("Please select an item: (1-5)\n");
        printf("1. Coffee\n");
        printf("2. Tea\n");
        printf("3. Juice\n");
        printf("4. Soda\n");
        printf("5. Exit\n");

        // Get the customer's choice
        scanf("%d", &choice);

        // Check if the customer has chosen to exit
        if (choice == 5)
        {
            break;
        }

        // Get the item number
        printf("Enter the item number: ");
        scanf("%d", &item_num);

        // Get the quantity
        printf("Enter the quantity: ");
        scanf("%d", &qty);

        // Calculate the total number of items
        total_items++;

        // Calculate the total amount
        total_amount += qty * item_num;

        // Store the item name
        strcpy(item_name, "Item ");
        item_name[strlen(item_name) + 1] = item_num;

        // Print the order confirmation
        printf("Order confirmation:\n");
        printf("Item: %s\n", item_name);
        printf("Quantity: %d\n", qty);
        printf("Price: $%d\n", item_num * qty);

        // Repeat the process for the next item
    }

    // Calculate the total cost
    int total_cost = total_amount + 10;

    // Print the total cost
    printf("Total cost: $%d\n", total_cost);

    // Thank the customer
    printf("Thank you for your order!\n");

    return 0;
}