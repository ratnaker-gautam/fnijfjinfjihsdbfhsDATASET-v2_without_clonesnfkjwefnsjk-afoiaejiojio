//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: retro
#include <stdio.h>
#include <string.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the array
void addItem(char name, float price, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    // If the array is full, print an error message
    printf("Error: The array is full.\n");
}

// Function to calculate the total cost of an order
float calculateTotalCost() {
    float totalCost = 0.0f;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            totalCost += items[i].price * items[i].quantity;
        }
    }

    return totalCost;
}

// Function to print the order
void printOrder() {
    printf("Order:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d @ %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }

    printf("Total Cost: %.2f\n", calculateTotalCost());
}

int main() {
    // Add some items to the array
    addItem("Coffee", 2.50, 3);
    addItem("Tea", 2.00, 2);
    addItem("Juice", 1.50, 1);

    // Print the order
    printOrder();

    return 0;
}