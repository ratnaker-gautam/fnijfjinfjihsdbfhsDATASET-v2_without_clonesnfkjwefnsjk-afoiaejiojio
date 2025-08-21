//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, item_no, quantity;
    float total_price = 0.0f;
    char name[20];

    printf("Welcome to the C Cafe Billing System!\n");
    printf("Please enter your name: ");
    scanf("%s", name);

    printf("Please select an item: \n");
    printf("1. Coffee \n");
    printf("2. Tea \n");
    printf("3. Juice \n");
    printf("4. Milkshake \n");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            item_no = 1;
            quantity = 1;
            total_price += 50.0f;
            break;
        case 2:
            item_no = 2;
            quantity = 1;
            total_price += 40.0f;
            break;
        case 3:
            item_no = 3;
            quantity = 1;
            total_price += 30.0f;
            break;
        case 4:
            item_no = 4;
            quantity = 1;
            total_price += 20.0f;
            break;
        default:
            printf("Invalid selection.\n");
            break;
    }

    printf("Please enter the quantity of the item: ");
    scanf("%d", &quantity);

    total_price *= quantity;

    printf("Thank you, %s, for your order! Your total price is: $%.2f", name, total_price);

    return 0;
}