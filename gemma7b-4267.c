//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a coffee item
typedef struct CoffeeItem {
    char name[20];
    float price;
    int quantity;
} CoffeeItem;

// Define the structure of a customer
typedef struct Customer {
    char name[20];
    int tableNumber;
    float totalBill;
} Customer;

// Create an array of coffee items
CoffeeItem coffeeItems[] = {
    {"Cappuccino", 5.0, 0},
    {"Latte", 4.0, 0},
    {"Americano", 3.0, 0},
    {"Mocha", 5.5, 0},
    {"Macchiato", 4.5, 0}
};

// Create an array of customers
Customer customers[] = {
    {"John Doe", 1, 0.0},
    {"Jane Doe", 2, 0.0},
    {"Peter Pan", 3, 0.0}
};

// Function to add a coffee item to a customer's order
void addItem(Customer *customer, CoffeeItem *item) {
    customer->totalBill += item->price * item->quantity;
    item->quantity++;
}

// Function to calculate the total bill for a customer
float calculateTotalBill(Customer *customer) {
    float totalBill = 0.0;
    for (int i = 0; i < 5; i++) {
        CoffeeItem *item = &coffeeItems[i];
        if (item->quantity > 0) {
            totalBill += item->price * item->quantity;
        }
    }
    return totalBill;
}

int main() {
    // Add coffee items to customers' orders
    addItem(&customers[0], &coffeeItems[0]);
    addItem(&customers[0], &coffeeItems[2]);
    addItem(&customers[1], &coffeeItems[1]);
    addItem(&customers[2], &coffeeItems[3]);

    // Calculate the total bill for each customer
    customers[0].totalBill = calculateTotalBill(&customers[0]);
    customers[1].totalBill = calculateTotalBill(&customers[1]);
    customers[2].totalBill = calculateTotalBill(&customers[2]);

    // Print the total bill for each customer
    for (int i = 0; i < 3; i++) {
        printf("Customer: %s, Table Number: %d, Total Bill: %.2f\n", customers[i].name, customers[i].tableNumber, customers[i].totalBill);
    }

    return 0;
}