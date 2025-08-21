//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: thoughtful
#include <stdio.h>
#include <string.h>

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
float calculate_total(int num_items) {
    float total = 0;
    for (int i = 0; i < num_items; i++) {
        total += items[i].price * items[i].quantity;
    }

    return total;
}

// Function to print the bill
void print_bill(int num_items) {
    printf("Bill:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: %d @ %.2f = %.2f\n", items[i].name, items[i].quantity, items[i].price, items[i].price * items[i].quantity);
    }

    printf("Total Cost: %.2f\n", calculate_total(num_items));
    printf("Thank you for your order!\n");
}

int main() {
    // Add some items to the array
    add_item("Coffee", 2.50, 2);
    add_item("Tea", 3.00, 1);
    add_item("Juice", 2.00, 3);

    // Print the bill
    print_bill(3);

    return 0;
}