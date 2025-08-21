//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50

typedef struct {
    int id;
    char name[50];
    char address[100];
    int phone;
} Customer;

typedef struct {
    int id;
    char name[50];
    int price;
    int quantity;
} Item;

typedef struct {
    Customer customers[MAX_CUSTOMERS];
    Item items[MAX_ITEMS];
    int numCustomers;
    int numItems;
} Store;

void initStore(Store* store) {
    store->numCustomers = 0;
    store->numItems = 0;
}

void addCustomer(Store* store, Customer customer) {
    if (store->numCustomers >= MAX_CUSTOMERS) {
        printf("Error: Maximum number of customers reached.\n");
        return;
    }
    memcpy(&store->customers[store->numCustomers], &customer, sizeof(Customer));
    store->numCustomers++;
}

void addItem(Store* store, Item item) {
    if (store->numItems >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    memcpy(&store->items[store->numItems], &item, sizeof(Item));
    store->numItems++;
}

void printCustomers(Store* store) {
    printf("Customers:\n");
    for (int i = 0; i < store->numCustomers; i++) {
        printf("ID: %d, Name: %s, Address: %s, Phone: %d\n", store->customers[i].id, store->customers[i].name, store->customers[i].address, store->customers[i].phone);
    }
}

void printItems(Store* store) {
    printf("Items:\n");
    for (int i = 0; i < store->numItems; i++) {
        printf("ID: %d, Name: %s, Price: %d, Quantity: %d\n", store->items[i].id, store->items[i].name, store->items[i].price, store->items[i].quantity);
    }
}

int main() {
    Store store;
    initStore(&store);

    Customer customer1 = { 1, "John Doe", "123 Main St.", 5551234 };
    Customer customer2 = { 2, "Jane Smith", "456 Elm St.", 5555678 };

    addCustomer(&store, customer1);
    addCustomer(&store, customer2);

    printCustomers(&store);

    Item item1 = { 1, "Aspirin", 10 };
    Item item2 = { 2, "Tylenol", 20 };

    addItem(&store, item1);
    addItem(&store, item2);

    printItems(&store);

    return 0;
}