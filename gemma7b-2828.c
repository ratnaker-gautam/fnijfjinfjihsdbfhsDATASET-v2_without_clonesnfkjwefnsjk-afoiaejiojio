//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, quantity, total = 0, i;
    char name[20];
    float price;

    // Menu Display
    printf("\t\t\t*** Welcome to Caffeinated Dreams ***\n");
    printf("------------------------\n");
    printf("1. Americano\t\t$2.50\n");
    printf("2. Cappuccino\t\t$3.00\n");
    printf("3. Latte\t\t$3.50\n");
    printf("4. Mocha\t\t$4.00\n");
    printf("------------------------\n");

    // Customer Information
    printf("Enter your name: ");
    scanf("%s", name);

    // Order Selection
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Item Quantity
    printf("Enter the quantity of your item: ");
    scanf("%d", &quantity);

    // Price Calculation
    switch (choice)
    {
        case 1:
            price = 2.50;
            break;
        case 2:
            price = 3.00;
            break;
        case 3:
            price = 3.50;
            break;
        case 4:
            price = 4.00;
            break;
    }

    // Total Calculation
    total = quantity * price;

    // Order Summary
    printf("\n\t\t\t*** Order Summary ***\n");
    printf("------------------------\n");
    printf("Name: %s\n", name);
    printf("Choice: %d - %s\n", choice, name);
    printf("Quantity: %d\n", quantity);
    printf("Total Cost: $%.2f\n", total);
    printf("------------------------\n");

    // Thank You
    printf("Thank you for visiting Caffeinated Dreams, %s! See you next time!\n", name);

    return 0;
}