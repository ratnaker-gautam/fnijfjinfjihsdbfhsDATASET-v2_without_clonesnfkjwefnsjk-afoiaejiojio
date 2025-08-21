//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, item_no, quantity, total = 0, i;
    char name[20];
    float price, total_price = 0.0;

    printf("Welcome to C Cafe!\n");
    printf("Please enter your name: ");
    scanf("%s", name);

    printf("Please select an item: \n");
    printf("1. Coffee\n");
    printf("2. Tea\n");
    printf("3. Juice\n");
    printf("Enter item number: ");
    scanf("%d", &item_no);

    switch (item_no)
    {
        case 1:
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            price = 50.00;
            total = quantity * price;
            break;
        case 2:
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            price = 40.00;
            total = quantity * price;
            break;
        case 3:
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            price = 30.00;
            total = quantity * price;
            break;
        default:
            printf("Invalid item number.\n");
            break;
    }

    total_price = total;

    printf("Total cost: $%.2f\n", total_price);
    printf("Thank you for visiting C Cafe, %s!\n", name);

    return 0;
}