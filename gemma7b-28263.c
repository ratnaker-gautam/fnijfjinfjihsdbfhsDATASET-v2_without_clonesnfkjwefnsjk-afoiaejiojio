//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store item details
struct item {
    char name[50];
    int price;
    int quantity;
};

// Define a function to calculate total cost
int calculateTotalCost(struct item items[], int numItems) {
    int totalCost = 0;
    for (int i = 0; i < numItems; i++) {
        totalCost += items[i].price * items[i].quantity;
    }
    return totalCost;
}

// Define a function to generate invoice
void generateInvoice(struct item items[], int numItems) {
    printf("--------------------------------------------------------\n");
    printf("Invoice\n");
    printf("--------------------------------------------------------\n");
    printf("Items:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s - %d units @ %d each = %d\n", items[i].name, items[i].quantity, items[i].price, items[i].price * items[i].quantity);
    }
    printf("Total Cost: $%d\n", calculateTotalCost(items, numItems));
    printf("Payment: $%d\n", calculateTotalCost(items, numItems) + 10);
    printf("Change: $%d\n", calculateTotalCost(items, numItems) + 10 - calculateTotalCost(items, numItems));
    printf("--------------------------------------------------------\n");
}

int main() {
    // Create an array of items
    struct item items[] = {
        {"Coffee", 5, 2},
        {"Tea", 3, 3},
        {"Juice", 7, 1}
    };

    // Calculate the total cost
    int totalCost = calculateTotalCost(items, 3);

    // Generate the invoice
    generateInvoice(items, 3);

    return 0;
}