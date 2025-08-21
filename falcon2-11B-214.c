//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define data structures
typedef struct {
    char name[50];
    int quantity;
} Product;

typedef struct {
    char name[50];
    float price;
} Order;

typedef struct {
    char name[50];
    float weight;
} Shipping;

// Define functions
bool isValidQuantity(int quantity) {
    if (quantity >= 0) {
        return true;
    } else {
        return false;
    }
}

bool isValidWeight(float weight) {
    if (weight >= 0.0) {
        return true;
    } else {
        return false;
    }
}

void processOrder(Order *order) {
    printf("Processing order: %s\n", order->name);
    // Code to process the order goes here
    printf("Order processed.\n");
}

void printInventory(Product *products, int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

void printShipping(Shipping *shipments, int numShipments) {
    for (int i = 0; i < numShipments; i++) {
        printf("Shipping: %s - %f\n", shipments[i].name, shipments[i].weight);
    }
}

int main() {
    // Initialize inventory
    Product products[] = {
        {"Product A", 100},
        {"Product B", 50},
        {"Product C", 150},
    };
    int numProducts = sizeof(products) / sizeof(Product);

    // Initialize orders
    Order orders[] = {
        {"Order 1", 5.00},
        {"Order 2", 10.00},
        {"Order 3", 15.00},
    };
    int numOrders = sizeof(orders) / sizeof(Order);

    // Initialize shipments
    Shipping shipments[] = {
        {"Shipping 1", 2.5},
        {"Shipping 2", 3.0},
        {"Shipping 3", 1.5},
    };
    int numShipments = sizeof(shipments) / sizeof(Shipping);

    // Process orders
    for (int i = 0; i < numOrders; i++) {
        processOrder(&orders[i]);
    }

    // Print inventory
    printf("Inventory:\n");
    printInventory(products, numProducts);

    // Print shipments
    printf("Shipments:\n");
    printShipping(shipments, numShipments);

    return 0;
}