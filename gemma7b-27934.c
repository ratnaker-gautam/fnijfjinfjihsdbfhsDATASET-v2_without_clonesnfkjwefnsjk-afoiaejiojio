//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: protected
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

int main() {
    int i, totalItems = 0;

    // Create a loop to add items to the array
    for (i = 0; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        printf("Enter item name: ");
        scanf("%s", items[i].name);

        printf("Enter item quantity: ");
        scanf("%d", &items[i].quantity);

        printf("Enter item price: ");
        scanf("%f", &items[i].price);

        totalItems++;
    }

    // Calculate the total cost of the items
    float totalCost = 0;
    for (i = 0; i < totalItems; i++) {
        totalCost += items[i].quantity * items[i].price;
    }

    // Print the bill
    printf("----------------------------------------\n");
    printf("C Cafe Billing System\n");
    printf("----------------------------------------\n");

    printf("Total items: %d\n", totalItems);

    printf("Total cost: %.2f\n", totalCost);

    printf("----------------------------------------\n");
    printf("Thank you for your visit to C Cafe!\n");
    printf("----------------------------------------\n");

    return 0;
}