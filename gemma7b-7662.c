//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store item information
typedef struct Item {
    char name[50];
    float price;
    int quantity;
} Item;

// Define a function to calculate total cost
float calculateTotalCost(Item item, int quantity) {
    return item.price * quantity;
}

// Define a function to print the bill
void printBill(Item item, int quantity, float totalCost) {
    printf("Item: %s\n", item.name);
    printf("Quantity: %d\n", quantity);
    printf("Price: %.2f\n", item.price);
    printf("Total Cost: %.2f\n", totalCost);
    printf("\n");
}

int main() {
    // Create an array of items
    Item items[] = {
        {"Coffee", 5.0, 2},
        {"Tea", 3.0, 1},
        {"Juice", 4.0, 3}
    };

    // Calculate the total cost for each item
    float totalCost = calculateTotalCost(items[0], items[0].quantity);
    printBill(items[0], items[0].quantity, totalCost);

    totalCost = calculateTotalCost(items[1], items[1].quantity);
    printBill(items[1], items[1].quantity, totalCost);

    totalCost = calculateTotalCost(items[2], items[2].quantity);
    printBill(items[2], items[2].quantity, totalCost);

    // Calculate the total cost for all items
    float totalBill = totalCost;

    // Print the total bill
    printf("Total Bill: %.2f\n", totalBill);

    return 0;
}