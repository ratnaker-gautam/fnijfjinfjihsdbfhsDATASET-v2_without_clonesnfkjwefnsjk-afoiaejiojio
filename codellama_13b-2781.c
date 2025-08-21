//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 20
#define MAX_DESC_LENGTH 50

struct item {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESC_LENGTH];
    float price;
};

struct customer {
    char name[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    int age;
    float balance;
    struct item items[MAX_ITEMS];
    int num_items;
};

void print_menu(struct item items[], int num_items) {
    printf("Menu:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - %s\n", i + 1, items[i].name, items[i].description);
    }
}

void print_customer(struct customer customer) {
    printf("Name: %s\n", customer.name);
    printf("Address: %s\n", customer.address);
    printf("Age: %d\n", customer.age);
    printf("Balance: %.2f\n", customer.balance);
    printf("Items:\n");
    for (int i = 0; i < customer.num_items; i++) {
        printf(" %d. %s - %.2f\n", i + 1, customer.items[i].name, customer.items[i].price);
    }
}

int main() {
    struct item items[MAX_ITEMS] = {
        {"Coffee", "Black hot coffee", 1.50},
        {"Latte", "Frothy coffee with milk", 2.50},
        {"Cappuccino", "Espresso with milk and foam", 3.00},
        {"Mocha", "Espresso, chocolate syrup, and milk", 3.50},
        {"Americano", "Espresso with hot water", 2.00}
    };

    struct customer customers[MAX_ITEMS] = {
        {"Alice", "123 Main St", 25, 10.00, items[0], 1},
        {"Bob", "456 Elm St", 32, 15.00, items[1], 2},
        {"Charlie", "789 Oak St", 45, 20.00, items[2], 3},
        {"David", "987 Maple St", 28, 25.00, items[3], 4}
    };

    print_menu(items, 5);
    print_customer(customers[0]);
    print_customer(customers[1]);
    print_customer(customers[2]);
    print_customer(customers[3]);

    return 0;
}