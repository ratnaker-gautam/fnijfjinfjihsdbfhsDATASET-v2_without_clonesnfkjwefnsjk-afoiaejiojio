//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NAME_LENGTH 50
#define MAX_WAREHOUSE_CAPACITY 100
#define MAX_NUM_ITEMS 50

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_NUM_ITEMS];
    int capacity;
    int current_size;
} Warehouse;

void add_item(Warehouse* warehouse, const char* item_name, int quantity);
void print_warehouse(const Warehouse* warehouse);
void search_item(const Warehouse* warehouse, const char* item_name);

void init_warehouse(Warehouse* warehouse) {
    warehouse->capacity = MAX_WAREHOUSE_CAPACITY;
    warehouse->current_size = 0;
}

void add_item(Warehouse* warehouse, const char* item_name, int quantity) {
    if (warehouse->current_size >= warehouse->capacity) {
        printf("Warehouse is full.\n");
        return;
    }

    strcpy(warehouse->items[warehouse->current_size].name, item_name);
    warehouse->items[warehouse->current_size].quantity = quantity;
    warehouse->current_size++;
}

void print_warehouse(const Warehouse* warehouse) {
    printf("Warehouse contents:\n");
    for (int i = 0; i < warehouse->current_size; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

void search_item(const Warehouse* warehouse, const char* item_name) {
    for (int i = 0; i < warehouse->current_size; i++) {
        if (strcmp(warehouse->items[i].name, item_name) == 0) {
            printf("Item '%s' found. Quantity: %d.\n", item_name, warehouse->items[i].quantity);
            return;
        }
    }

    printf("Item '%s' not found.\n", item_name);
}

int main() {
    Warehouse my_warehouse;
    init_warehouse(&my_warehouse);

    add_item(&my_warehouse, "Sherlock's pipe", 12);
    add_item(&my_warehouse, "Magnifying glass", 5);
    add_item(&my_warehouse, "Notebook", 10);
    add_item(&my_warehouse, "Holmes' coat", 1);
    add_item(&my_warehouse, "221B Baker Street keys", 1);

    print_warehouse(&my_warehouse);

    search_item(&my_warehouse, "Sherlock's pipe");
    search_item(&my_warehouse, "Moriarity's hat"); // Holmes would not have Moriarity's hat in his warehouse!

    return 0;
}