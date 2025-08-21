//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct item {
    char name[20];
    float price;
    int quantity;
} item_t;

// Create an array of items
item_t items[MAX_ITEMS];

// Function to add an item to the array
void add_item(char* name, float price, int quantity) {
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
float calculate_total_cost() {
    int i = 0;
    float total_cost = 0.0f;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            total_cost += items[i].price * items[i].quantity;
        }
    }

    return total_cost;
}

// Function to print the bill
void print_bill() {
    int i = 0;
    printf("---------------------------------------------------\n");
    printf("           C Cafe Billing System\n");
    printf("---------------------------------------------------\n");
    printf("Item Name:\t\tQuantity:\t\tPrice:\t\tTotal Cost:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s\t\t%d\t\t%.2f\t\t%.2f\n", items[i].name, items[i].quantity, items[i].price, items[i].price * items[i].quantity);
        }
    }

    printf("---------------------------------------------------\n");
    printf("Total Cost:\t\t\t%.2f\n", calculate_total_cost());
    printf("---------------------------------------------------\n");
    printf("Thank you for your order!\n");
}

int main() {
    // Add some items to the array
    add_item("Coffee", 2.50, 5);
    add_item("Tea", 3.00, 3);
    add_item("Juice", 2.00, 2);

    // Print the bill
    print_bill();

    return 0;
}