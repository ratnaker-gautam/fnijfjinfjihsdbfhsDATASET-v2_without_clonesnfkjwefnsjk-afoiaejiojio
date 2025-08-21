//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to store customer data
typedef struct {
    int id;
    char name[50];
    double balance;
} customer;

// Define a struct to store item data
typedef struct {
    int id;
    char name[50];
    double price;
} item;

// Create an array of customers
customer customers[10] = {
    { 1, "Alice", 100.00 },
    { 2, "Bob", 200.00 },
    { 3, "Carol", 300.00 },
    { 4, "Dave", 400.00 },
    { 5, "Eve", 500.00 },
    { 6, "Frank", 600.00 },
    { 7, "George", 700.00 },
    { 8, "Helen", 800.00 },
    { 9, "Ian", 900.00 },
    { 10, "Jack", 1000.00 }
};

// Create an array of items
item items[10] = {
    { 1, "Coffee", 2.50 },
    { 2, "Tea", 3.00 },
    { 3, "Soda", 3.50 },
    { 4, "Juice", 4.00 },
    { 5, "Water", 1.50 },
    { 6, "Cake", 5.00 },
    { 7, "Pie", 6.00 },
    { 8, "Donut", 3.00 },
    { 9, "Muffin", 4.00 },
    { 10, "Cookie", 2.00 }
};

// Generate a random number between min and max
int random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Get a customer by their ID
customer* get_customer(int id) {
    for (int i = 0; i < 10; i++) {
        if (customers[i].id == id) {
            return &customers[i];
        }
    }

    return NULL;
}

// Get an item by their ID
item* get_item(int id) {
    for (int i = 0; i < 10; i++) {
        if (items[i].id == id) {
            return &items[i];
        }
    }

    return NULL;
}

// Print a receipt
void print_receipt(customer* customer, item* items[], int num_items) {
    double total = 0.00;

    printf("=======================================\n");
    printf("             Cafe Cyberpunk             \n");
    printf("=======================================\n");
    printf("Customer: %s\n", customer->name);
    printf("Balance: $%.2f\n", customer->balance);
    printf("\n");

    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("    - %s: $%.2f\n", items[i]->name, items[i]->price);
        total += items[i]->price;
    }

    printf("\n");
    printf("Total: $%.2f\n", total);
    printf("=======================================\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Get the customer's ID
    int customer_id = random_number(1, 10);

    // Get the customer's data
    customer* customer = get_customer(customer_id);

    // Generate a random number of items
    int num_items = random_number(1, 5);

    // Get the items' data
    item* items[num_items];
    for (int i = 0; i < num_items; i++) {
        int item_id = random_number(1, 10);
        items[i] = get_item(item_id);
    }

    // Print the receipt
    print_receipt(customer, items, num_items);

    return 0;
}