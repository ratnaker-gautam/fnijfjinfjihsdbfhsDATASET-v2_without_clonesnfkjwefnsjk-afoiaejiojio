//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: irregular
// Cafe Billing System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define constants
#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 20
#define MAX_PRICE 100000

// Define structure for items
typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} Item;

// Define structure for customer
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float balance;
} Customer;

// Function to calculate total price
float calculateTotal(Item items[], int numItems) {
    float total = 0;
    for (int i = 0; i < numItems; i++) {
        total += items[i].price;
    }
    return total;
}

// Function to add items to the bill
void addItems(Item items[], int *numItems, char *itemName, float itemPrice) {
    // Check if there is space for the new item
    if (*numItems >= MAX_ITEMS) {
        printf("Error: bill is full\n");
        return;
    }

    // Add the item to the bill
    strcpy(items[*numItems].name, itemName);
    items[*numItems].price = itemPrice;
    (*numItems)++;
}

// Function to display bill
void displayBill(Customer *customer, Item items[], int numItems) {
    // Calculate the total price
    float total = calculateTotal(items, numItems);

    // Display the bill
    printf("Customer: %s (%d)\n", customer->name, customer->age);
    printf("Total price: %.2f\n", total);
    printf("Items:\n");
    for (int i = 0; i < numItems; i++) {
        printf(" - %s: %.2f\n", items[i].name, items[i].price);
    }
}

// Function to charge customer
void chargeCustomer(Customer *customer, float amount) {
    // Check if the customer has enough balance
    if (customer->balance < amount) {
        printf("Error: insufficient balance\n");
        return;
    }

    // Charge the customer
    customer->balance -= amount;
}

int main() {
    // Initialize variables
    Item items[MAX_ITEMS];
    int numItems = 0;
    Customer customer = {"John Doe", 25, 1000};
    char itemName[MAX_NAME_LENGTH];
    float itemPrice;

    // Add items to the bill
    addItems(items, &numItems, "Coffee", 2.5);
    addItems(items, &numItems, "Cake", 10);
    addItems(items, &numItems, "Tea", 1.5);

    // Display the bill
    displayBill(&customer, items, numItems);

    // Charge the customer
    chargeCustomer(&customer, 15);

    return 0;
}