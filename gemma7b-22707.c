//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, quantity, i, total_amount = 0;
    char name[20];

    // Menu options
    printf("Welcome to the C Cafe!\n");
    printf("Please select an item:\n");
    printf("1. Coffee (Rs. 50)\n");
    printf("2. Tea (Rs. 40)\n");
    printf("3. Juice (Rs. 30)\n");
    printf("4. Milkshake (Rs. 60)\n");

    // Get the user's choice
    scanf("Enter your choice: ", &choice);

    // Calculate the quantity
    printf("Enter the quantity: ");
    scanf("%d", &quantity);

    // Calculate the total amount
    switch (choice)
    {
        case 1:
            total_amount = quantity * 50;
            break;
        case 2:
            total_amount = quantity * 40;
            break;
        case 3:
            total_amount = quantity * 30;
            break;
        case 4:
            total_amount = quantity * 60;
            break;
    }

    // Get the user's name
    printf("Enter your name: ");
    scanf("%s", name);

    // Print the bill
    printf("Bill for %s:\n", name);
    printf("Item: Coffee (x%d)\n", quantity);
    printf("Total amount: Rs. %d\n", total_amount);
    printf("Thank you for visiting the C Cafe, %s!\n", name);
    printf("Come again soon!");

    return 0;
}