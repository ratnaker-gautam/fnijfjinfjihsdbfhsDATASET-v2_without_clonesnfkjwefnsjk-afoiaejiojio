//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 10

typedef struct Item {
    char name[20];
    int quantity;
    double price;
} Item;

typedef struct Customer {
    char name[20];
    char address[100];
    int phone_number;
} Customer;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

void add_item(char name, int quantity, double price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Inventory full.\n");
}

void add_customer(char name, char address, int phone_number) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0] == '\0') {
            strcpy(customers[i].name, name);
            strcpy(customers[i].address, address);
            customers[i].phone_number = phone_number;
            return;
        }
    }

    printf("Error: Customer list full.\n");
}

void view_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d - %.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void view_customers() {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0] != '\0') {
            printf("%s - %s - %d\n", customers[i].name, customers[i].address, customers[i].phone_number);
        }
    }
}

int main() {
    add_item("Apple", 10, 1.20);
    add_item("Banana", 5, 0.80);
    add_customer("John Doe", "123 Main St.", 555123);
    add_customer("Jane Doe", "456 Oak Ave.", 555246);

    view_items();
    view_customers();

    return 0;
}