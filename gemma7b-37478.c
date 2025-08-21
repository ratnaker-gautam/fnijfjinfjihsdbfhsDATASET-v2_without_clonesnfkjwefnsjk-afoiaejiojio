//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("cls");
    int item_no, qty, total_items = 0, total_cost = 0;
    float item_price;
    char item_name[20];

    // Display menu
    printf("Welcome to The Coffee Cafe!\n");
    printf("------------------------\n");
    printf("1. Coffee\n");
    printf("2. Tea\n");
    printf("3. Juice\n");
    printf("4. Mocktail\n");
    printf("5. Sandwich\n");
    printf("------------------------\n");

    // Get item number
    printf("Enter item number: ");
    scanf("%d", &item_no);

    // Get item name
    printf("Enter item name: ");
    scanf("%s", item_name);

    // Get item price
    printf("Enter item price: ");
    scanf("%f", &item_price);

    // Get item quantity
    printf("Enter item quantity: ");
    scanf("%d", &qty);

    // Calculate total items and cost
    total_items++;
    total_cost += qty * item_price;

    // Display order confirmation
    printf("Order Confirmation:\n");
    printf("Item No.: %d\n", item_no);
    printf("Item Name: %s\n", item_name);
    printf("Item Price: %.2f\n", item_price);
    printf("Quantity: %d\n", qty);
    printf("Total Cost: %.2f\n", total_cost);

    // Display total items and cost
    printf("Total Items: %d\n", total_items);
    printf("Total Cost: %.2f\n", total_cost);

    // Prompt for further orders
    printf("Do you want to place another order? (Y/N): ");
    char order_choice;
    scanf("%c", &order_choice);

    // Repeat the above process if the user enters Y
    if (order_choice == 'Y')
    {
        main();
    }

    // Exit the program
    printf("Thank you for visiting The Coffee Cafe! Have a nice day!\n");
    return 0;
}