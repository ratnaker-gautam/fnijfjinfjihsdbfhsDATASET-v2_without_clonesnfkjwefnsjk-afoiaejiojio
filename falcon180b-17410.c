//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_CUSTOMERS 1000

typedef struct {
    char name[50];
    int id;
    float balance;
} Customer;

typedef struct {
    char name[50];
    int id;
    float price;
    int quantity;
} Item;

Customer customers[MAX_CUSTOMERS];
Item items[MAX_ITEMS];

int numCustomers = 0;
int numItems = 0;

void addCustomer(Customer* customer) {
    strcpy(customers[numCustomers].name, customer->name);
    customers[numCustomers].id = customer->id;
    customers[numCustomers].balance = customer->balance;
    numCustomers++;
}

void addItem(Item* item) {
    strcpy(items[numItems].name, item->name);
    items[numItems].id = item->id;
    items[numItems].price = item->price;
    items[numItems].quantity = item->quantity;
    numItems++;
}

void printCustomers() {
    printf("Customers:\n");
    for (int i = 0; i < numCustomers; i++) {
        printf("%d. %s (%d) - Balance: %.2f\n", i+1, customers[i].name, customers[i].id, customers[i].balance);
    }
}

void printItems() {
    printf("\nItems:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s (%d) - Price: %.2f - Quantity: %d\n", i+1, items[i].name, items[i].id, items[i].price, items[i].quantity);
    }
}

int main() {
    // Add customers
    Customer customer1 = {"John Doe", 1, 1000.00};
    Customer customer2 = {"Jane Smith", 2, 2000.00};
    addCustomer(&customer1);
    addCustomer(&customer2);

    // Add items
    Item item1 = {"Aspirin", 1, 5.00, 100};
    Item item2 = {"Paracetamol", 2, 7.50, 50};
    addItem(&item1);
    addItem(&item2);

    // Print customers and items
    printCustomers();
    printItems();

    return 0;
}