//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSES 10
#define MAX_ITEMS 20
#define MAX_QUANTITY 100

typedef struct {
    char name[50];
    int id;
    int quantity;
} Item;

typedef struct {
    char name[50];
    int id;
    Item items[MAX_ITEMS];
} Warehouse;

Warehouse warehouses[MAX_WAREHOUSES];
int num_warehouses = 0;

void add_item(int warehouse_id, char* item_name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (warehouses[warehouse_id].items[i].quantity == 0) {
            strcpy(warehouses[warehouse_id].items[i].name, item_name);
            warehouses[warehouse_id].items[i].quantity = quantity;
            break;
        }
    }
}

void remove_item(int warehouse_id, char* item_name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(warehouses[warehouse_id].items[i].name, item_name) == 0) {
            warehouses[warehouse_id].items[i].quantity = 0;
            break;
        }
    }
}

void display_warehouse(int warehouse_id) {
    printf("\nWarehouse %d:\n", warehouse_id);
    printf("----------------------\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (warehouses[warehouse_id].items[i].quantity > 0) {
            printf("%s: %d\n", warehouses[warehouse_id].items[i].name, warehouses[warehouse_id].items[i].quantity);
        }
    }
}

void create_warehouse(char* name, int id) {
    if (num_warehouses < MAX_WAREHOUSES) {
        strcpy(warehouses[num_warehouses].name, name);
        warehouses[num_warehouses].id = id;
        num_warehouses++;
    } else {
        printf("Maximum number of warehouses reached.\n");
    }
}

int main() {
    create_warehouse("Warehouse A", 1);
    create_warehouse("Warehouse B", 2);

    add_item(1, "Item 1", 20);
    add_item(1, "Item 2", 30);
    add_item(2, "Item 1", 10);

    remove_item(1, "Item 2");

    display_warehouse(1);
    display_warehouse(2);

    return 0;
}