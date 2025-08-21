//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: imaginative
// Warehouse Management System Example Program
// By John Doe

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define data structures
struct Product {
    char name[20];
    int quantity;
    float price;
};

struct Order {
    char name[20];
    int quantity;
    float price;
};

struct Stock {
    char name[20];
    int quantity;
    float price;
};

// Define functions
void printProducts(struct Product *products, int numProducts) {
    int i;
    printf("Product List:\n");
    for (i = 0; i < numProducts; i++) {
        printf("%d. %s - $%.2f\n", i + 1, products[i].name, products[i].price);
    }
}

void printOrders(struct Order *orders, int numOrders) {
    int i;
    printf("Order List:\n");
    for (i = 0; i < numOrders; i++) {
        printf("%d. %s - %d units - $%.2f\n", i + 1, orders[i].name, orders[i].quantity, orders[i].price);
    }
}

void printStock(struct Stock *stock, int numStock) {
    int i;
    printf("Stock List:\n");
    for (i = 0; i < numStock; i++) {
        printf("%d. %s - %d units - $%.2f\n", i + 1, stock[i].name, stock[i].quantity, stock[i].price);
    }
}

void processOrder(struct Order *orders, struct Stock *stock, int numOrders, int numStock) {
    int i, j, k;
    for (i = 0; i < numOrders; i++) {
        for (j = 0; j < numStock; j++) {
            if (strcmp(orders[i].name, stock[j].name) == 0) {
                if (orders[i].quantity <= stock[j].quantity) {
                    stock[j].quantity -= orders[i].quantity;
                    orders[i].quantity = 0;
                } else {
                    orders[i].quantity -= stock[j].quantity;
                    stock[j].quantity = 0;
                }
            }
        }
    }
}

int main() {
    // Define variables
    struct Product products[] = {
        {"Apple", 10, 1.50},
        {"Banana", 20, 0.50},
        {"Cherry", 30, 2.00},
        {"Durian", 40, 3.00},
        {"Elderberry", 50, 4.00}
    };
    struct Order orders[] = {
        {"Apple", 5, 7.50},
        {"Banana", 10, 5.00},
        {"Cherry", 15, 15.00},
        {"Durian", 20, 12.00},
        {"Elderberry", 25, 20.00}
    };
    struct Stock stock[] = {
        {"Apple", 50, 1.50},
        {"Banana", 40, 0.50},
        {"Cherry", 30, 2.00},
        {"Durian", 20, 3.00},
        {"Elderberry", 10, 4.00}
    };
    int numProducts = 5;
    int numOrders = 5;
    int numStock = 5;

    // Print product list
    printProducts(products, numProducts);

    // Print order list
    printOrders(orders, numOrders);

    // Print stock list
    printStock(stock, numStock);

    // Process orders
    processOrder(orders, stock, numOrders, numStock);

    // Print updated stock list
    printStock(stock, numStock);

    return 0;
}