//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[50];
    char address[100];
    int phone;
} Customer;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

int num_items = 0;
int num_customers = 0;

void add_item(Item* new_item) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(items[num_items].name, new_item->name);
    items[num_items].quantity = new_item->quantity;
    items[num_items].price = new_item->price;
    num_items++;
}

void add_customer(Customer* new_customer) {
    if (num_customers >= MAX_CUSTOMERS) {
        printf("Error: Maximum number of customers reached.\n");
        return;
    }
    strcpy(customers[num_customers].name, new_customer->name);
    strcpy(customers[num_customers].address, new_customer->address);
    customers[num_customers].phone = new_customer->phone;
    num_customers++;
}

void print_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - %d units - $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void print_customers() {
    printf("Customers:\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%s - %s - %d\n", customers[i].name, customers[i].address, customers[i].phone);
    }
}

int main() {
    // Initialize items
    Item milk = {"Milk", 10, 3.50};
    Item bread = {"Bread", 5, 2.00};
    Item eggs = {"Eggs", 6, 2.50};
    add_item(&milk);
    add_item(&bread);
    add_item(&eggs);

    // Initialize customers
    Customer john = {"John Doe", "123 Main St", 5551234};
    Customer jane = {"Jane Smith", "456 Elm St", 5555678};
    add_customer(&john);
    add_customer(&jane);

    // Print items and customers
    print_items();
    print_customers();

    return 0;
}