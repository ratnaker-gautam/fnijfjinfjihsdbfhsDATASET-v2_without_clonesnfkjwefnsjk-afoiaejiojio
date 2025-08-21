//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_SIZE 20

struct product {
    char name[MAX_PRODUCT_SIZE];
    int quantity;
};

struct warehouse {
    struct product products[MAX_WAREHOUSE_SIZE];
    int size;
};

void initialize_warehouse(struct warehouse* warehouse) {
    warehouse->size = 0;
}

void add_product(struct warehouse* warehouse, char* name, int quantity) {
    if (warehouse->size >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->products[warehouse->size].name, name);
    warehouse->products[warehouse->size].quantity = quantity;
    warehouse->size++;
}

void display_warehouse(struct warehouse* warehouse) {
    printf("Warehouse contents:\n");
    for (int i = 0; i < warehouse->size; i++) {
        printf("%s: %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

void remove_product(struct warehouse* warehouse, char* name) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->size--;
            for (int j = i; j < warehouse->size; j++) {
                strcpy(warehouse->products[j].name, warehouse->products[j+1].name);
                warehouse->products[j].quantity = warehouse->products[j+1].quantity;
            }
            break;
        }
    }
}

void update_product_quantity(struct warehouse* warehouse, char* name, int quantity) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = quantity;
            break;
        }
    }
}

int main() {
    struct warehouse warehouse;
    initialize_warehouse(&warehouse);
    add_product(&warehouse, "Apples", 100);
    add_product(&warehouse, "Oranges", 50);
    display_warehouse(&warehouse);
    remove_product(&warehouse, "Apples");
    update_product_quantity(&warehouse, "Oranges", 75);
    display_warehouse(&warehouse);
    return 0;
}