//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_SIZE 100

struct product {
    char name[50];
    int quantity;
    float price;
};

struct warehouse {
    struct product products[MAX_WAREHOUSE_SIZE];
    int size;
};

void initializeWarehouse(struct warehouse *warehouse) {
    warehouse->size = 0;
    for (int i = 0; i < MAX_WAREHOUSE_SIZE; i++) {
        warehouse->products[i].quantity = 0;
        warehouse->products[i].price = 0.0;
    }
}

void addProduct(struct warehouse *warehouse, char *name, int quantity, float price) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity += quantity;
            return;
        }
    }
    strcpy(warehouse->products[warehouse->size].name, name);
    warehouse->products[warehouse->size].quantity = quantity;
    warehouse->products[warehouse->size].price = price;
    warehouse->size++;
}

void removeProduct(struct warehouse *warehouse, char *name) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->size--;
            for (int j = i; j < warehouse->size; j++) {
                strcpy(warehouse->products[j].name, warehouse->products[j + 1].name);
                warehouse->products[j].quantity = warehouse->products[j + 1].quantity;
                warehouse->products[j].price = warehouse->products[j + 1].price;
            }
            return;
        }
    }
}

void displayWarehouse(struct warehouse *warehouse) {
    printf("Warehouse:\n");
    for (int i = 0; i < warehouse->size; i++) {
        printf("Name: %s\nQuantity: %d\nPrice: $%.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    struct warehouse warehouse;
    initializeWarehouse(&warehouse);

    addProduct(&warehouse, "Apples", 100, 0.50);
    addProduct(&warehouse, "Bananas", 50, 0.25);
    addProduct(&warehouse, "Oranges", 200, 0.75);

    displayWarehouse(&warehouse);

    removeProduct(&warehouse, "Bananas");

    displayWarehouse(&warehouse);

    return 0;
}