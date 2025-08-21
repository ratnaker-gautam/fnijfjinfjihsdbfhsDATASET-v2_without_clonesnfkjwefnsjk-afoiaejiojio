//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 1000

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
    int location;
} Product;

Product warehouse[MAX_WAREHOUSE_SIZE];
int currentProductCount = 0;

void initializeWarehouse() {
    for (int i = 0; i < MAX_WAREHOUSE_SIZE; i++) {
        warehouse[i].location = -1;
    }
}

int hash(char* name) {
    unsigned int hash = 0;
    for (int i = 0; i < strlen(name); i++) {
        hash = (hash * 31) ^ tolower(name[i]);
    }
    return hash % MAX_WAREHOUSE_SIZE;
}

int searchProduct(char* name) {
    int index = hash(name);
    Product* product = &warehouse[index];

    while (product->location!= -1 && strcmp(product->name, name)!= 0) {
        product++;
    }

    if (product->location == -1) {
        return -1;
    }

    return product->location;
}

void addProduct(char* name, int quantity) {
    int index = hash(name);
    Product* product = &warehouse[index];

    while (product->location!= -1) {
        product++;
    }

    strcpy(product->name, name);
    product->quantity = quantity;
    product->location = currentProductCount;
    currentProductCount++;
}

void removeProduct(char* name) {
    int index = hash(name);
    Product* product = &warehouse[index];

    while (product->location!= -1 && strcmp(product->name, name)!= 0) {
        product++;
    }

    if (product->location!= -1) {
        product->location = -1;
    }
}

void printWarehouse() {
    for (int i = 0; i < MAX_WAREHOUSE_SIZE; i++) {
        Product* product = &warehouse[i];

        while (product->location!= -1) {
            printf("%s\t%d\t%d\n", product->name, product->quantity, product->location);
            product++;
        }
    }
}

int main() {
    initializeWarehouse();

    addProduct("Apple", 10);
    addProduct("Banana", 20);
    addProduct("Orange", 30);

    printWarehouse();

    removeProduct("Banana");

    printWarehouse();

    return 0;
}