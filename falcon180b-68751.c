//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50

typedef struct {
    int id;
    char name[50];
    int balance;
} Customer;

typedef struct {
    int id;
    char name[50];
    int quantity;
    int price;
} Item;

Customer customers[MAX_CUSTOMERS];
Item items[MAX_ITEMS];

void generateRandomCustomer() {
    customers[0].id = rand() % MAX_CUSTOMERS;
    customers[0].balance = rand() % 1000;
    sprintf(customers[0].name, "Customer %d", customers[0].id);
}

void generateRandomItem() {
    items[0].id = rand() % MAX_ITEMS;
    items[0].quantity = rand() % 100;
    items[0].price = rand() % 1000;
    sprintf(items[0].name, "Item %d", items[0].id);
}

void displayCustomer(Customer c) {
    printf("ID: %d\n", c.id);
    printf("Name: %s\n", c.name);
    printf("Balance: %d\n", c.balance);
}

void displayItem(Item i) {
    printf("ID: %d\n", i.id);
    printf("Name: %s\n", i.name);
    printf("Quantity: %d\n", i.quantity);
    printf("Price: %d\n", i.price);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        generateRandomCustomer();
        displayCustomer(customers[i]);
    }
    for (int i = 0; i < MAX_ITEMS; i++) {
        generateRandomItem();
        displayItem(items[i]);
    }
    return 0;
}