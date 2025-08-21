//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("cls");

    // Define variables
    int item_no;
    char item_name[20];
    float item_price;
    int quantity;
    float total_amount = 0.0f;

    // Loop until the user enters "q"
    while (1)
    {
        // Get the item number, name, and price
        printf("Enter item number: ");
        scanf("%d", &item_no);

        printf("Enter item name: ");
        scanf("%s", item_name);

        printf("Enter item price: ");
        scanf("%f", &item_price);

        // Get the quantity
        printf("Enter quantity: ");
        scanf("%d", &quantity);

        // Calculate the total amount
        float item_total = item_price * quantity;
        total_amount += item_total;

        // Check if the user wants to continue
        printf("Enter 'q' to quit or any key to continue: ");
        char continue_char = getchar();

        // Break out of the loop if the user enters "q"
        if (continue_char == 'q')
        {
            break;
        }
    }

    // Print the total amount
    printf("Total amount: $%.2f", total_amount);

    // Prompt the user to pay
    printf("Please pay the total amount: ");
    float payment = 0.0f;

    // Get the payment
    scanf("%f", &payment);

    // Calculate the change
    float change = payment - total_amount;

    // Print the change
    printf("Change: $%.2f", change);

    return 0;
}