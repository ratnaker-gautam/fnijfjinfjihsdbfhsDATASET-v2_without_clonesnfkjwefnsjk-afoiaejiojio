//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the item structure
typedef struct Item {
    char name[20];
    int price;
    int quantity;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the array
void addItem(char *name, int price, int quantity) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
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
int calculateTotalCost() {
    int i = 0;
    int totalCost = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            totalCost += items[i].price * items[i].quantity;
        }
    }

    return totalCost;
}

// Function to print the order
void printOrder() {
    int i = 0;
    printf("Order:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s - %d @ %d\n", items[i].name, items[i].quantity, items[i].price);
        }
    }

    printf("Total Cost: $%d\n", calculateTotalCost());
}

int main() {
    // Add some items to the array
    addItem("Coffee", 5, 3);
    addItem("Tea", 3, 2);
    addItem("Juice", 4, 1);

    // Print the order
    printOrder();

    return 0;
}