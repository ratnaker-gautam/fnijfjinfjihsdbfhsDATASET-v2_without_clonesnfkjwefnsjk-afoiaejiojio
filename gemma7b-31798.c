//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct Item {
    char name[20];
    int price;
    int quantity;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the array
void addItem(char name, int price, int quantity) {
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

// Function to print the bill
void printBill() {
    int i = 0;
    printf("------------------------------------------------\n");
    printf("C Cafe Billing System\n");
    printf("------------------------------------------------\n");
    printf("Items:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d x %d = %d\n", items[i].name, items[i].quantity, items[i].price, items[i].quantity * items[i].price);
        }
    }
    printf("Total Cost: %d\n", calculateTotalCost());
    printf("------------------------------------------------\n");
}

int main() {
    // Add some items to the array
    addItem("Coffee", 50, 2);
    addItem("Tea", 40, 1);
    addItem("Juice", 30, 0);
    addItem("Milk", 20, 3);

    // Print the bill
    printBill();

    return 0;
}