//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

// Create an array of items
Item items[MAX_ITEMS] = {
    {"Coffee", 2.50, 0},
    {"Tea", 2.25, 0},
    {"Juice", 2.00, 0},
    {"Soda", 1.75, 0},
    {"Water", 1.50, 0},
    {"Smoothie", 3.00, 0},
    {"Pancakes", 3.50, 0},
    {"Waffles", 3.25, 0},
    {"Toast", 2.75, 0},
    {"Fruit", 2.00, 0}
};

// Define the function to calculate the total cost of an order
float calculateTotalCost(Item items[], int numItems) {
    float totalCost = 0.0f;
    for (int i = 0; i < numItems; i++) {
        totalCost += items[i].price * items[i].quantity;
    }
    return totalCost;
}

// Define the function to print the order
void printOrder(Item items[], int numItems) {
    printf("Your order:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s: %d, price: $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
    printf("Total cost: $%.2f\n", calculateTotalCost(items, numItems));
}

int main() {
    // Create an order
    Item items[2] = {
        {"Coffee", 2.50, 2},
        {"Pancakes", 3.50, 1}
    };

    // Print the order
    printOrder(items, 2);

    return 0;
}