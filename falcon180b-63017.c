//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    char name[50];
    int quantity;
    int price;
} Item;

typedef struct {
    Item item[MAX_SIZE];
    int size;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->size = 0;
}

void addItem(Warehouse *warehouse, Item item) {
    if (warehouse->size >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    warehouse->item[warehouse->size++] = item;
}

void removeItem(Warehouse *warehouse, char *name) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->item[i].name, name) == 0) {
            warehouse->size--;
            for (int j = i; j < warehouse->size; j++) {
                warehouse->item[j] = warehouse->item[j+1];
            }
            printf("Item removed successfully.\n");
            return;
        }
    }
    printf("Item not found.\n");
}

void displayWarehouse(Warehouse *warehouse) {
    printf("Warehouse contents:\n");
    for (int i = 0; i < warehouse->size; i++) {
        printf("%s - %d units - $%d\n", warehouse->item[i].name, warehouse->item[i].quantity, warehouse->item[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    addItem(&warehouse, (Item) {"Laptop", 20, 1000});
    addItem(&warehouse, (Item) {"Monitor", 10, 500});
    addItem(&warehouse, (Item) {"Keyboard", 30, 50});

    displayWarehouse(&warehouse);

    removeItem(&warehouse, "Keyboard");

    displayWarehouse(&warehouse);

    return 0;
}