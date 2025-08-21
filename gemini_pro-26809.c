//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WAREHOUSE_SIZE 100

typedef struct item {
    char name[50];
    int quantity;
    float price;
} item_t;

item_t warehouse[WAREHOUSE_SIZE];

void add_item(char *name, int quantity, float price) {
    for (int i = 0; i < WAREHOUSE_SIZE; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            warehouse[i].quantity += quantity;
            return;
        }
    }

    for (int i = 0; i < WAREHOUSE_SIZE; i++) {
        if (strcmp(warehouse[i].name, "") == 0) {
            strcpy(warehouse[i].name, name);
            warehouse[i].quantity = quantity;
            warehouse[i].price = price;
            return;
        }
    }

    printf("Warehouse is full!\n");
}

void remove_item(char *name, int quantity) {
    for (int i = 0; i < WAREHOUSE_SIZE; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            if (warehouse[i].quantity >= quantity) {
                warehouse[i].quantity -= quantity;
                return;
            } else {
                printf("Not enough items in stock!\n");
                return;
            }
        }
    }

    printf("Item not found!\n");
}

void print_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < WAREHOUSE_SIZE; i++) {
        if (strcmp(warehouse[i].name, "") != 0) {
            printf("%s: %d (%f credits)\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
        }
    }
}

int main() {
    // Add some items to the warehouse
    add_item("Cyberpunk 2077", 10, 59.99);
    add_item("The Witcher 3: Wild Hunt", 15, 49.99);
    add_item("Grand Theft Auto V", 20, 59.99);
    add_item("Red Dead Redemption 2", 12, 59.99);
    add_item("Call of Duty: Modern Warfare", 18, 59.99);

    // Print the inventory
    print_inventory();

    // Remove some items from the warehouse
    remove_item("Cyberpunk 2077", 5);
    remove_item("The Witcher 3: Wild Hunt", 3);

    // Print the inventory again
    print_inventory();

    return 0;
}