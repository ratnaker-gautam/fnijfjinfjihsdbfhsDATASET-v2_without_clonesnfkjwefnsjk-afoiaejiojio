//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ITEMS 100
#define MAX_SUPPLIERS 50

struct item {
    char name[100];
    int quantity;
    float price;
    int supplier_id;
};

struct supplier {
    char name[100];
    int id;
};

struct warehouse {
    struct item items[MAX_ITEMS];
    struct supplier suppliers[MAX_SUPPLIERS];
    int num_items;
    int num_suppliers;
};

void initialize_warehouse(struct warehouse *warehouse) {
    warehouse->num_items = 0;
    warehouse->num_suppliers = 0;
}

void add_item(struct warehouse *warehouse, char *name, int quantity, float price, int supplier_id) {
    if (warehouse->num_items == MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    struct item *item = &warehouse->items[warehouse->num_items];
    strcpy(item->name, name);
    item->quantity = quantity;
    item->price = price;
    item->supplier_id = supplier_id;

    warehouse->num_items++;
}

void add_supplier(struct warehouse *warehouse, char *name, int id) {
    if (warehouse->num_suppliers == MAX_SUPPLIERS) {
        printf("Error: Maximum number of suppliers reached.\n");
        return;
    }

    struct supplier *supplier = &warehouse->suppliers[warehouse->num_suppliers];
    strcpy(supplier->name, name);
    supplier->id = id;

    warehouse->num_suppliers++;
}

void print_items(struct warehouse *warehouse) {
    printf("Items in the warehouse:\n");
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("%s - %d units - $%.2f - Supplier: %d\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price, warehouse->items[i].supplier_id);
    }
}

void print_suppliers(struct warehouse *warehouse) {
    printf("Suppliers:\n");
    for (int i = 0; i < warehouse->num_suppliers; i++) {
        printf("%s - ID: %d\n", warehouse->suppliers[i].name, warehouse->suppliers[i].id);
    }
}

int main() {
    struct warehouse my_warehouse;
    initialize_warehouse(&my_warehouse);

    add_item(&my_warehouse, "Apples", 100, 0.50, 1);
    add_item(&my_warehouse, "Oranges", 50, 0.75, 2);
    add_supplier(&my_warehouse, "Fruit Co.", 1);
    add_supplier(&my_warehouse, "Veggie Co.", 2);

    print_items(&my_warehouse);
    print_suppliers(&my_warehouse);

    return 0;
}