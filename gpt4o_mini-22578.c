//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price_per_unit;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->count = 0;
}

int addItem(Warehouse *warehouse, int id, const char *name, int quantity, float price_per_unit) {
    if (warehouse->count >= MAX_ITEMS) {
        printf("Warehouse is full!\n");
        return -1;
    }
    warehouse->items[warehouse->count].id = id;
    strncpy(warehouse->items[warehouse->count].name, name, sizeof(warehouse->items[warehouse->count].name) - 1);
    warehouse->items[warehouse->count].quantity = quantity;
    warehouse->items[warehouse->count].price_per_unit = price_per_unit;
    warehouse->count++;
    return 0;
}

int removeItem(Warehouse *warehouse, int id) {
    for (int i = 0; i < warehouse->count; i++) {
        if (warehouse->items[i].id == id) {
            for (int j = i; j < warehouse->count - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            warehouse->count--;
            return 0;
        }
    }
    printf("Item with ID %d not found.\n", id);
    return -1;
}

float calculateTotalInventoryValue(Warehouse *warehouse) {
    float totalValue = 0.0;
    for (int i = 0; i < warehouse->count; i++) {
        totalValue += (warehouse->items[i].quantity * warehouse->items[i].price_per_unit);
    }
    return totalValue;
}

void displayWarehouse(Warehouse *warehouse) {
    printf("Warehouse Inventory:\n");
    printf("ID\tName\t\tQuantity\tPrice per Unit\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < warehouse->count; i++) {
        printf("%d\t%s\t\t%d\t\t%.2f\n",
               warehouse->items[i].id,
               warehouse->items[i].name,
               warehouse->items[i].quantity,
               warehouse->items[i].price_per_unit);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    addItem(&warehouse, 1, "Item1", 50, 10.0);
    addItem(&warehouse, 2, "Item2", 30, 20.0);
    addItem(&warehouse, 3, "Item3", 20, 15.0);

    displayWarehouse(&warehouse);

    float totalValue = calculateTotalInventoryValue(&warehouse);
    printf("Total Inventory Value: %.2f\n", totalValue);

    removeItem(&warehouse, 2);
    printf("\nAfter removing Item with ID 2:\n");
    displayWarehouse(&warehouse);

    totalValue = calculateTotalInventoryValue(&warehouse);
    printf("Total Inventory Value: %.2f\n", totalValue);

    return 0;
}