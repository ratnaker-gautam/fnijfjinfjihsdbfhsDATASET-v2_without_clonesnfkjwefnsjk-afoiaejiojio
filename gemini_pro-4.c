//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SKUS 1000
#define MAX_LENGTH 50
#define MAX_LOCATIONS 10

struct SKU {
    char name[MAX_LENGTH];
    int quantity;
    char location[MAX_LENGTH];
};

struct Warehouse {
    struct SKU skus[MAX_SKUS];
    int num_skus;
    char locations[MAX_LOCATIONS][MAX_LENGTH];
    int num_locations;
};

void print_warehouse(struct Warehouse *warehouse) {
    printf("Warehouse inventory:\n");
    for (int i = 0; i < warehouse->num_skus; i++) {
        printf("%s: %d units, located at %s\n", warehouse->skus[i].name, warehouse->skus[i].quantity, warehouse->skus[i].location);
    }
}

void add_sku(struct Warehouse *warehouse, struct SKU sku) {
    if (warehouse->num_skus == MAX_SKUS) {
        printf("Error: Warehouse is full.\n");
        return;
    }
    warehouse->skus[warehouse->num_skus] = sku;
    warehouse->num_skus++;
}

void remove_sku(struct Warehouse *warehouse, char *name) {
    int index = -1;
    for (int i = 0; i < warehouse->num_skus; i++) {
        if (strcmp(warehouse->skus[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Error: SKU not found.\n");
        return;
    }
    for (int i = index; i < warehouse->num_skus - 1; i++) {
        warehouse->skus[i] = warehouse->skus[i + 1];
    }
    warehouse->num_skus--;
}

void move_sku(struct Warehouse *warehouse, char *name, char *new_location) {
    int index = -1;
    for (int i = 0; i < warehouse->num_skus; i++) {
        if (strcmp(warehouse->skus[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Error: SKU not found.\n");
        return;
    }
    strcpy(warehouse->skus[index].location, new_location);
}

void find_sku(struct Warehouse *warehouse, char *name) {
    int index = -1;
    for (int i = 0; i < warehouse->num_skus; i++) {
        if (strcmp(warehouse->skus[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Error: SKU not found.\n");
        return;
    }
    printf("SKU %s is located at %s\n", warehouse->skus[index].name, warehouse->skus[index].location);
}

int main() {
    struct Warehouse warehouse;
    warehouse.num_skus = 0;
    warehouse.num_locations = 0;
    
    struct SKU sku1 = {"Widget", 100, "A1"};
    struct SKU sku2 = {"Gadget", 50, "B2"};
    struct SKU sku3 = {"Gizmo", 25, "C3"};
    
    add_sku(&warehouse, sku1);
    add_sku(&warehouse, sku2);
    add_sku(&warehouse, sku3);
    
    print_warehouse(&warehouse);
    
    remove_sku(&warehouse, "Gadget");
    
    move_sku(&warehouse, "Widget", "B2");
    
    find_sku(&warehouse, "Gizmo");
    
    return 0;
}