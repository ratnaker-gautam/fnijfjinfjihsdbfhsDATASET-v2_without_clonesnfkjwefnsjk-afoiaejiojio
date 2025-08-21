//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define structures
struct Item {
    int id;
    char name[50];
    int quantity;
};

struct Warehouse {
    int id;
    char name[50];
    struct Item items[100];
    int numItems;
};

int main() {
    // Create a warehouse
    struct Warehouse warehouse;
    strcpy(warehouse.name, "Romeo's Warehouse");
    warehouse.id = 123;
    warehouse.numItems = 0;
    
    // Create items
    struct Item item1, item2;
    strcpy(item1.name, "Apple");
    item1.quantity = 50;
    strcpy(item2.name, "Banana");
    item2.quantity = 100;
    
    // Add items to the warehouse
    warehouse.items[warehouse.numItems].id = 1;
    strcpy(warehouse.items[warehouse.numItems].name, item1.name);
    warehouse.items[warehouse.numItems].quantity = item1.quantity;
    warehouse.numItems++;
    
    warehouse.items[warehouse.numItems].id = 2;
    strcpy(warehouse.items[warehouse.numItems].name, item2.name);
    warehouse.items[warehouse.numItems].quantity = item2.quantity;
    warehouse.numItems++;
    
    // Print the warehouse details
    printf("Warehouse: %s\n", warehouse.name);
    printf("ID: %d\n", warehouse.id);
    printf("Items:\n");
    for (int i = 0; i < warehouse.numItems; i++) {
        printf("- %s: %d\n", warehouse.items[i].name, warehouse.items[i].quantity);
    }
    
    return 0;
}