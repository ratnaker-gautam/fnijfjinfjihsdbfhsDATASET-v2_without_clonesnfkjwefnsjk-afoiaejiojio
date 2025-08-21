//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: Donald Knuth
#include <stdio.h>

typedef enum {
    ITEM_PURCHASED,
    ITEM_RECEIVED,
    ITEM_SHIPPED,
    ITEM_RESTOCKED
} ItemStatus;

typedef struct {
    char item_name[100];
    int quantity;
    ItemStatus status;
} Item;

typedef struct {
    char warehouse_name[100];
    int capacity;
    int occupied;
} Warehouse;

int main() {
    int num_warehouses = 3;
    int num_items = 5;

    Warehouse warehouses[num_warehouses];
    Item items[num_items];

    for (int i = 0; i < num_warehouses; i++) {
        warehouses[i].capacity = 100;
        warehouses[i].occupied = 0;
    }

    for (int i = 0; i < num_items; i++) {
        items[i].quantity = 10;
        strcpy(items[i].item_name, "Item #");
        items[i].status = ITEM_PURCHASED;
    }

    // Example usage of WMS
    printf("Item #1 is purchased and received.\n");
    items[0].status = ITEM_RECEIVED;
    printf("Item #2 is shipped and restocked.\n");
    items[1].status = ITEM_RESTOCKED;

    for (int i = 0; i < num_warehouses; i++) {
        printf("Warehouse #%d has %d items.\n", i+1, warehouses[i].occupied);
    }

    return 0;
}