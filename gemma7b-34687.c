//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

typedef struct Customer {
    char name[20];
    int customer_id;
    float total_spent;
} Customer;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

void addItem(Item item) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, item.name);
            items[i].quantity = item.quantity;
            items[i].price = item.price;
            return;
        }
    }

    printf("Error: Inventory is full.\n");
}

void removeItem(char *name) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            items[i].quantity = 0;
            items[i].price = 0.0f;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void updateQuantity(char *name, int quantity) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void calculateTotalSpent(Customer customer) {
    int i = 0;
    float total_spent = 0.0f;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, customer.name) == 0) {
            total_spent += items[i].price * items[i].quantity;
        }
    }

    customer.total_spent = total_spent;
}

void printCustomer(Customer customer) {
    printf("Name: %s, Customer ID: %d, Total Spent: %.2f\n", customer.name, customer.customer_id, customer.total_spent);
}

int main() {
    Item item1 = {"Item 1", 10, 10.0f};
    addItem(item1);

    Item item2 = {"Item 2", 5, 20.0f};
    addItem(item2);

    Customer customer1 = {"Customer 1", 1, 50.0f};
    calculateTotalSpent(customer1);

    printCustomer(customer1);

    removeItem("Item 1");

    calculateTotalSpent(customer1);

    printCustomer(customer1);

    return 0;
}