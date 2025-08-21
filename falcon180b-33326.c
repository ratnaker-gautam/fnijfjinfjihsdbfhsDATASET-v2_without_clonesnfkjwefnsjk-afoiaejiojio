//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    Item item[MAX_SIZE];
    int size;
} Warehouse;

void initWarehouse(Warehouse *warehouse) {
    warehouse->size = 0;
}

void addItem(Warehouse *warehouse, Item item) {
    if (warehouse->size >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->item[warehouse->size].name, item.name);
    warehouse->item[warehouse->size].quantity = item.quantity;
    warehouse->item[warehouse->size].price = item.price;
    warehouse->size++;
}

void displayItems(Warehouse warehouse) {
    printf("Items in the warehouse:\n");
    for (int i = 0; i < warehouse.size; i++) {
        printf("%s - %d units - $%.2f\n", warehouse.item[i].name, warehouse.item[i].quantity, warehouse.item[i].price);
    }
}

void searchItem(Warehouse warehouse, char *name) {
    for (int i = 0; i < warehouse.size; i++) {
        if (strcmp(warehouse.item[i].name, name) == 0) {
            printf("Found item: %s\n", name);
            printf("Quantity: %d\n", warehouse.item[i].quantity);
            printf("Price: $%.2f\n", warehouse.item[i].price);
            return;
        }
    }
    printf("Item not found.\n");
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, (Item) {"Apple", 100, 0.50});
    addItem(&warehouse, (Item) {"Banana", 200, 0.25});
    addItem(&warehouse, (Item) {"Orange", 300, 0.75});

    displayItems(warehouse);

    searchItem(warehouse, "Banana");

    return 0;
}