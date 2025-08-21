//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_INVENTORY 1000

typedef struct {
    char item[20];
    int quantity;
} Item;

typedef struct {
    char item[20];
    int quantity;
} Inventory;

typedef struct {
    char item[20];
    int quantity;
} Order;

typedef struct {
    char item[20];
    int quantity;
} Request;

typedef struct {
    char item[20];
    int quantity;
} Warehouse;

void initialize_warehouse() {
    Warehouse warehouse;
    strcpy(warehouse.item, "Item 1");
    warehouse.quantity = 100;
    printf("Initialized warehouse with item: %s, quantity: %d\n", warehouse.item, warehouse.quantity);
}

void process_order(Order order) {
    Warehouse warehouse;
    strcpy(warehouse.item, order.item);
    warehouse.quantity = order.quantity;
    printf("Processed order for item: %s, quantity: %d\n", warehouse.item, warehouse.quantity);
}

void process_request(Request request) {
    Inventory inventory;
    strcpy(inventory.item, request.item);
    inventory.quantity = request.quantity;
    printf("Processed request for item: %s, quantity: %d\n", inventory.item, inventory.quantity);
}

void main() {
    Warehouse warehouse;
    initialize_warehouse();
    Order order;
    strcpy(order.item, "Item 1");
    order.quantity = 10;
    process_order(order);
    Request request;
    strcpy(request.item, "Item 1");
    request.quantity = 20;
    process_request(request);
}