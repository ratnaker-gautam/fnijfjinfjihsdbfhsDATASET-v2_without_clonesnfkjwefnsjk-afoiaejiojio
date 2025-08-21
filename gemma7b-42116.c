//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("cls");
    int choice, item_no, quantity;
    float total_amount = 0.0;

    // Display menu
    printf("Welcome to The Coffee Shop!\n");
    printf("--------------------\n");
    printf("1. Coffee\n");
    printf("2. Tea\n");
    printf("3. Juice\n");
    printf("4. Snacks\n");
    printf("Enter your choice: ");

    // Get user choice
    scanf("%d", &choice);

    // Calculate item price based on choice
    switch (choice)
    {
        case 1:
            item_no = 1;
            quantity = 0;
            printf("Enter the quantity: ");
            scanf("%d", &quantity);
            total_amount += quantity * 50.0;
            break;
        case 2:
            item_no = 2;
            quantity = 0;
            printf("Enter the quantity: ");
            scanf("%d", &quantity);
            total_amount += quantity * 40.0;
            break;
        case 3:
            item_no = 3;
            quantity = 0;
            printf("Enter the quantity: ");
            scanf("%d", &quantity);
            total_amount += quantity * 30.0;
            break;
        case 4:
            item_no = 4;
            quantity = 0;
            printf("Enter the quantity: ");
            scanf("%d", &quantity);
            total_amount += quantity * 20.0;
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    // Display total amount
    printf("Total amount: $%.2f\n", total_amount);

    // Prompt for payment
    printf("Please pay the total amount: $%.2f", total_amount);

    // Get payment
    float payment = 0.0;
    scanf("%f", &payment);

    // Calculate change
    float change = payment - total_amount;

    // Display change
    printf("Change: $%.2f\n", change);

    // Thank you message
    printf("Thank you for visiting The Coffee Shop!\n");

    return 0;
}