//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: active
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int item_no, quantity, i, total_items = 0;
    float price, total_amount = 0.0f;
    char item_name[50];

    // Create a loop to get the items
    while (1)
    {
        printf("Enter item number: ");
        scanf("%d", &item_no);

        if (item_no == 0)
            break;

        printf("Enter item name: ");
        scanf("%s", item_name);

        printf("Enter quantity: ");
        scanf("%d", &quantity);

        printf("Enter price: ");
        scanf("%f", &price);

        // Calculate the total cost of the item
        float item_cost = quantity * price;

        // Add the item to the total items and total amount
        total_items++;
        total_amount += item_cost;

        // Print the item details
        printf("Item No: %d\n", item_no);
        printf("Item Name: %s\n", item_name);
        printf("Quantity: %d\n", quantity);
        printf("Price: %.2f\n", price);
        printf("Item Cost: %.2f\n", item_cost);
        printf("-------------------------------------------------------\n");
    }

    // Print the total items and total amount
    printf("Total Items: %d\n", total_items);
    printf("Total Amount: %.2f\n", total_amount);

    // Calculate the tax and total amount with tax
    float tax = 0.10f;
    float total_amount_with_tax = total_amount * (1 + tax);

    // Print the total amount with tax
    printf("Total Amount with Tax: %.2f\n", total_amount_with_tax);

    // Thank the customer
    printf("Thank you for your order. Have a nice day!\n");

    return 0;
}