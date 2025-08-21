//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Declare variables
    int item_num = 1;
    char item_name[20];
    float item_price = 0.0;
    float total_price = 0.0;

    // Loop to get item information
    while (item_num)
    {
        // Get item name
        printf("Enter item name: ");
        scanf("%s", item_name);

        // Get item price
        printf("Enter item price: ");
        scanf("%f", &item_price);

        // Add item to total price
        total_price += item_price;

        // Increment item number
        item_num++;

        // Ask if user wants to continue
        printf("Do you want to add another item? (Y/N): ");
        char continue_yn;
        scanf("%c", &continue_yn);

        // Check if user wants to continue
        if (continue_yn == 'N')
        {
            break;
        }
    }

    // Calculate total cost
    total_price = total_price * 1.08;

    // Print receipt
    printf("----------------------------------------\n");
    printf("The Dragon's Den Cafe\n");
    printf("----------------------------------------\n");
    printf("Items:\n");
    for (int i = 0; i < item_num - 1; i++)
    {
        printf("%s - %.2f\n", item_name, item_price);
    }
    printf("Total Cost: %.2f\n", total_price);
    printf("Thank you for your visit to The Dragon's Den Cafe!\n");
    printf("----------------------------------------\n");

    return 0;
}