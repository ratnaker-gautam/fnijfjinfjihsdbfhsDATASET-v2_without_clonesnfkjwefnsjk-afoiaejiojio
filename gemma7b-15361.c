//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store item information
typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

// Define a function to calculate total cost
float calculateTotalCost(Item items[], int numItems) {
    float totalCost = 0.0f;
    for (int i = 0; i < numItems; i++) {
        totalCost += items[i].price * items[i].quantity;
    }
    return totalCost;
}

// Define a function to display bill
void displayBill(Item items[], int numItems, float totalCost) {
    printf("------------------------------------------------\n");
    printf("Welcome to the Coffee Cafe!\n");
    printf("------------------------------------------------\n");
    printf("Items:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s - %d units, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
    printf("------------------------------------------------\n");
    printf("Total Cost: $%.2f\n", totalCost);
    printf("Thank you for your visit!\n");
    printf("------------------------------------------------\n");
}

int main() {
    // Create an array of items
    Item items[] = {
        {"Coffee", 2.0f, 5},
        {"Tea", 1.5f, 3},
        {"Juice", 1.2f, 2},
        {"Smoothie", 2.5f, 4}
    };

    // Calculate the total cost
    float totalCost = calculateTotalCost(items, 4);

    // Display the bill
    displayBill(items, 4, totalCost);

    return 0;
}