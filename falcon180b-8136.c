//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_CUSTOMERS 100

typedef struct {
    char name[50];
    int id;
    float balance;
} Customer;

typedef struct {
    char name[50];
    int id;
    float price;
} Item;

Customer customers[MAX_CUSTOMERS];
Item items[MAX_ITEMS];

void addCustomer(Customer* customer) {
    int i = 0;
    while (i < MAX_CUSTOMERS && customers[i].id!= -1) {
        i++;
    }
    if (i == MAX_CUSTOMERS) {
        printf("Maximum number of customers reached.\n");
        return;
    }
    customers[i] = *customer;
    printf("Customer added successfully.\n");
}

void addItem(Item* item) {
    int i = 0;
    while (i < MAX_ITEMS && items[i].id!= -1) {
        i++;
    }
    if (i == MAX_ITEMS) {
        printf("Maximum number of items reached.\n");
        return;
    }
    items[i] = *item;
    printf("Item added successfully.\n");
}

void viewCustomers() {
    int i = 0;
    while (i < MAX_CUSTOMERS && customers[i].id!= -1) {
        printf("%d. %s (%d)\n", i+1, customers[i].name, customers[i].id);
        i++;
    }
}

void viewItems() {
    int i = 0;
    while (i < MAX_ITEMS && items[i].id!= -1) {
        printf("%d. %s (%d) - $%.2f\n", i+1, items[i].name, items[i].id, items[i].price);
        i++;
    }
}

void orderItem(int customerId, int itemId) {
    int i = 0;
    while (i < MAX_CUSTOMERS && customers[i].id!= customerId) {
        i++;
    }
    if (i == MAX_CUSTOMERS) {
        printf("Customer not found.\n");
        return;
    }
    int j = 0;
    while (j < MAX_ITEMS && items[j].id!= itemId) {
        j++;
    }
    if (j == MAX_ITEMS) {
        printf("Item not found.\n");
        return;
    }
    customers[i].balance -= items[j].price;
    printf("Order placed successfully.\n");
}

int main() {
    Customer customer1 = {"John Doe", 1, 100.00};
    addCustomer(&customer1);

    Item item1 = {"Coffee", 1, 3.50};
    addItem(&item1);

    viewCustomers();
    viewItems();

    orderItem(1, 1);

    viewCustomers();

    return 0;
}