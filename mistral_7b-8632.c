//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PRODUCTS 50
#define MAX_WAREHOUSES 10
#define MAX_QUANTITY 100

typedef struct {
    char name[50];
    int quantity;
    int location;
} Product;

typedef struct {
    char name[50];
    int capacity;
    Product products[MAX_QUANTITY];
} Warehouse;

void initWarehouses(Warehouse warehouses[MAX_WAREHOUSES]) {
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        sprintf(warehouses[i].name, "Warehouse %d", i + 1);
        warehouses[i].capacity = rand() % 100 + 1;
    }
}

void addProduct(Product* product, Warehouse* warehouses, int numWarehouses) {
    int found = 0;
    for (int i = 0; i < numWarehouses; i++) {
        if (warehouses[i].capacity > 0) {
            strcpy(product->name, "Product X"); // replace with actual product name
            product->quantity = rand() % 50 + 1;
            product->location = i;

            warehouses[i].capacity--;
            warehouses[i].products[warehouses[i].capacity] = *product;

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\033[1;1H\033[2J"); // clear console
        printf("!!!!!!!!! SHOCKED !!!!!!!!");
        printf("\nCould not add product to any warehouse.\n");
        exit(1);
    }
}

int main() {
    srand(time(NULL));

    Warehouse warehouses[MAX_WAREHOUSES];
    Product product;

    initWarehouses(warehouses);

    for (int i = 0; i < 10; i++) {
        addProduct(&product, warehouses, MAX_WAREHOUSES);
    }

    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        printf("\nName: %s, Capacity: %d", warehouses[i].name, warehouses[i].capacity);

        for (int j = 0; j < warehouses[i].capacity; j++) {
            printf("\nProduct Name: %s, Quantity: %d, Location: %d", warehouses[i].products[j].name, warehouses[i].products[j].quantity, warehouses[i].products[j].location);
        }
    }

    return 0;
}