//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store item information
typedef struct item {
    char name[50];
    int price;
    int quantity;
} item;

// Define a function to calculate total cost
int calculateTotalCost(item items[], int numItems) {
    int totalCost = 0;
    for (int i = 0; i < numItems; i++) {
        totalCost += items[i].price * items[i].quantity;
    }
    return totalCost;
}

// Define a function to print invoice
void printInvoice(item items[], int numItems) {
    printf("----------------------------------------\n");
    printf("Coffee Cafe Invoice\n");
    printf("----------------------------------------\n");
    printf("Items:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s - %d - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
    printf("Total Cost: $%d\n", calculateTotalCost(items, numItems));
    printf("Thank you for your visit!\n");
    printf("----------------------------------------\n");
}

int main() {
    // Create an array of items
    item items[] = {
        {"Coffee", 5, 3},
        {"Tea", 3, 2},
        {"Juice", 4, 1},
        {"Cookies", 2, 4}
    };

    // Calculate the total cost
    int totalCost = calculateTotalCost(items, 4);

    // Print the invoice
    printInvoice(items, 4);

    // Print the total cost
    printf("Total Cost: $%d\n", totalCost);

    return 0;
}