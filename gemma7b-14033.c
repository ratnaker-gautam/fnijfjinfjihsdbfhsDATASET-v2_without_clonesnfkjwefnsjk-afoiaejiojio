//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// Define the number of items
#define NUM_ITEMS 5

// Define the item structure
typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[NUM_ITEMS] = {
    {"Coffee", 10, 2.50},
    {"Tea", 8, 2.20},
    {"Juice", 6, 2.00},
    {"Smoothie", 4, 2.70},
    {"Water", 12, 1.80}
};

// Define the total cost function
float total_cost(int num_items, Item items[]) {
    float total_cost = 0.0;
    for (int i = 0; i < num_items; i++) {
        total_cost += items[i].quantity * items[i].price;
    }
    return total_cost;
}

// Define the bill function
void bill(int num_items, Item items[]) {
    printf("---------------------------------------------------\n");
    printf("C Cafe Billing System\n");
    printf("---------------------------------------------------\n");
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: %d @ %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
    printf("Total Cost: %.2f\n", total_cost(num_items, items));
    printf("---------------------------------------------------\n");
    printf("Thank you for your visit!\n");
    printf("---------------------------------------------------\n");
}

int main() {
    bill(3, items);
    return 0;
}