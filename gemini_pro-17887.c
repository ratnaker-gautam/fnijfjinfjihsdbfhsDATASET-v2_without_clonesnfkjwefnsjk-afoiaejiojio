//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_WAREHOUSES 10

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[50];
    Item items[MAX_ITEMS];
    int num_items;
} Warehouse;

Warehouse warehouses[MAX_WAREHOUSES];
int num_warehouses = 0;

void add_warehouse(char *name) {
    if (num_warehouses >= MAX_WAREHOUSES) {
        printf("Error: Maximum number of warehouses reached.\n");
        return;
    }

    strcpy(warehouses[num_warehouses].name, name);
    warehouses[num_warehouses].num_items = 0;
    num_warehouses++;
}

void add_item(char *warehouse_name, char *item_name, int quantity, float price) {
    int warehouse_index = -1;
    for (int i = 0; i < num_warehouses; i++) {
        if (strcmp(warehouses[i].name, warehouse_name) == 0) {
            warehouse_index = i;
            break;
        }
    }

    if (warehouse_index == -1) {
        printf("Error: Warehouse %s not found.\n", warehouse_name);
        return;
    }

    if (warehouses[warehouse_index].num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached in warehouse %s.\n", warehouse_name);
        return;
    }

    strcpy(warehouses[warehouse_index].items[warehouses[warehouse_index].num_items].name, item_name);
    warehouses[warehouse_index].items[warehouses[warehouse_index].num_items].quantity = quantity;
    warehouses[warehouse_index].items[warehouses[warehouse_index].num_items].price = price;
    warehouses[warehouse_index].num_items++;
}

void print_warehouse(char *warehouse_name) {
    int warehouse_index = -1;
    for (int i = 0; i < num_warehouses; i++) {
        if (strcmp(warehouses[i].name, warehouse_name) == 0) {
            warehouse_index = i;
            break;
        }
    }

    if (warehouse_index == -1) {
        printf("Error: Warehouse %s not found.\n", warehouse_name);
        return;
    }

    printf("Warehouse: %s\n", warehouses[warehouse_index].name);
    printf("Items:\n");
    for (int i = 0; i < warehouses[warehouse_index].num_items; i++) {
        printf(" - %s: %d @ $%.2f\n", warehouses[warehouse_index].items[i].name, warehouses[warehouse_index].items[i].quantity, warehouses[warehouse_index].items[i].price);
    }
}

void print_all_warehouses() {
    for (int i = 0; i < num_warehouses; i++) {
        print_warehouse(warehouses[i].name);
        printf("\n");
    }
}

int main() {
    add_warehouse("Warehouse A");
    add_item("Warehouse A", "Item 1", 10, 10.0);
    add_item("Warehouse A", "Item 2", 20, 20.0);

    add_warehouse("Warehouse B");
    add_item("Warehouse B", "Item 3", 30, 30.0);
    add_item("Warehouse B", "Item 4", 40, 40.0);

    print_all_warehouses();

    return 0;
}