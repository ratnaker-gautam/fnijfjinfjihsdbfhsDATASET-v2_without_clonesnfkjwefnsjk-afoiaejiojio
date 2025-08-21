//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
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

// Function to remove an item from the array
void removeItem(char name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            items[i].price = 0.0;
            items[i].quantity = 0;
            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: The item is not found.\n");
}

// Function to calculate the total cost of an order
float calculateTotalCost() {
    float totalCost = 0.0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            totalCost += items[i].price * items[i].quantity;
        }
    }

    return totalCost;
}

// Function to print the order
void printOrder() {
    printf("Order:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d @ %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }

    printf("Total Cost: %.2f\n", calculateTotalCost());
}

int main() {
    // Add some items to the array
    addItem("Coffee", 2.50, 5);
    addItem("Tea", 3.00, 2);
    addItem("Juice", 2.00, 3);

    // Print the order
    printOrder();

    // Remove an item from the array
    removeItem("Tea");

    // Print the updated order
    printOrder();

    return 0;
}