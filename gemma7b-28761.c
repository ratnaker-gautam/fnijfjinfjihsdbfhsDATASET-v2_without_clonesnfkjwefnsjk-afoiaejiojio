//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>

int main()
{
    // Define a struct to store item information
    typedef struct Item
    {
        char name[20];
        int price;
        int quantity;
    } Item;

    // Create an array of items
    Item items[] = {
        {"Cyberpunk Coffee", 10, 0},
        {"Mega-Brew", 12, 0},
        {"Jatropha Juice", 8, 0},
        {"Soylent Green", 9, 0}
    };

    // Define a function to calculate the total cost of an order
    int calculateTotalCost(Item *items, int numItems)
    {
        int totalCost = 0;
        for (int i = 0; i < numItems; i++)
        {
            totalCost += items[i].price * items[i].quantity;
        }
        return totalCost;
    }

    // Get the customer's name and order
    char customerName[20];
    printf("Enter your name: ");
    scanf("%s", customerName);

    int numItems;
    printf("Enter the number of items you want to order: ");
    scanf("%d", &numItems);

    // Create an array of item quantities
    int itemQuantities[numItems];
    printf("Enter the quantity of each item: ");
    for (int i = 0; i < numItems; i++)
    {
        scanf("%d", &itemQuantities[i]);
    }

    // Calculate the total cost of the order
    int totalCost = calculateTotalCost(items, numItems);

    // Print the order summary
    printf("Order Summary for %s:\n", customerName);
    printf("Items:\n");
    for (int i = 0; i < numItems; i++)
    {
        printf("%s - %d units @ %d = %d\n", items[i].name, itemQuantities[i], items[i].price, items[i].price * itemQuantities[i]);
    }
    printf("Total Cost: $%d\n", totalCost);

    // Print a receipt
    printf("-----------------------------------------\n");
    printf("Thank you for your order, %s! See you later!\n", customerName);
    printf("-----------------------------------------\n");

    return 0;
}