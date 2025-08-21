//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int choice, item_no, quantity, total_amount = 0;
    char name[20];

    // Display menu
    printf("Welcome to the Coffee Cafe!\n");
    printf("Please select an item:\n");
    printf("1. Coffee\n");
    printf("2. Tea\n");
    printf("3. Juice\n");
    printf("4. Cold Brew\n");

    // Get user input
    scanf("Enter your choice: ", &choice);

    // Calculate item cost based on user choice
    switch (choice)
    {
        case 1:
            item_no = 1;
            quantity = 1;
            total_amount += 50;
            break;
        case 2:
            item_no = 2;
            quantity = 1;
            total_amount += 40;
            break;
        case 3:
            item_no = 3;
            quantity = 1;
            total_amount += 30;
            break;
        case 4:
            item_no = 4;
            quantity = 1;
            total_amount += 60;
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    // Get user name and address
    printf("Please provide your name: ");
    scanf("Enter your name: ", name);

    // Calculate total amount
    total_amount *= quantity;

    // Print invoice
    printf("--------------------------------------------------------\n");
    printf("Name: %s\n", name);
    printf("Item No: %d\n", item_no);
    printf("Quantity: %d\n", quantity);
    printf("Total Amount: $%d\n", total_amount);
    printf("--------------------------------------------------------\n");

    // Thank you message
    printf("Thank you for your visit to the Coffee Cafe, %s! See you again soon!\n", name);

    return 0;
}