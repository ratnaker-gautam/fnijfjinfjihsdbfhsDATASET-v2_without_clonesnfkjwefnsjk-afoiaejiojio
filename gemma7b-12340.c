//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int item_no, quantity, total_items = 0, total_price = 0;
    char item_name[20];

    system("CLS");

    printf("---------------------------------------\n");
    printf("C Cafe Billing System - Shock Me!!!\n");
    printf("---------------------------------------\n");

    // Loop to get items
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

        // Calculate item price
        int item_price = quantity * 10;

        // Add item to total items and price
        total_items++;
        total_price += item_price;

        // Print item details
        printf("Item No: %d\n", item_no);
        printf("Item Name: %s\n", item_name);
        printf("Quantity: %d\n", quantity);
        printf("Item Price: $%d\n", item_price);
        printf("---------------------------------------\n");
    }

    // Calculate total bill
    int tax = total_price * 10 / 100;
    int total_amount = total_price + tax;

    // Print bill details
    printf("---------------------------------------\n");
    printf("Total Items: %d\n", total_items);
    printf("Total Price: $%d\n", total_price);
    printf("Tax: $%d\n", tax);
    printf("Total Amount: $%d\n", total_amount);
    printf("---------------------------------------\n");

    // Thank you message
    printf("Thank you for visiting C Cafe!!\n");

    return 0;
}