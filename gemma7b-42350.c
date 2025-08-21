//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the array
void addItem(char* name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name == NULL) {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If the array is full, print an error message
    printf("Error: The array is full.\n");
}

// Function to calculate the total cost of an order
float calculateTotalCost() {
    float totalCost = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name != NULL) {
            totalCost += items[i].quantity * items[i].price;
        }
    }

    return totalCost;
}

// Function to print the order
void printOrder() {
    printf("Order:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name != NULL) {
            printf("%s: %d @ %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }

    printf("Total cost: %.2f\n", calculateTotalCost());
}

int main() {
    // Add items to the array
    addItem("Coffee", 2, 3.50);
    addItem("Tea", 1, 2.00);
    addItem("Juice", 3, 2.50);

    // Print the order
    printOrder();

    return 0;
}