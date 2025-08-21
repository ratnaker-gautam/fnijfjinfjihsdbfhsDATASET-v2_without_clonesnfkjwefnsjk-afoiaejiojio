//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 50
#define MAX_NAME_LENGTH 20
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LENGTH + 1];
    int quantity;
} Product;

typedef struct {
    int id;
    Product product;
} DatabaseEntry;

DatabaseEntry database[MAX_PRODUCTS];

void initializeDatabase() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(database[i].product.name, "");
        database[i].product.quantity = 0;
        database[i].id = i + 1;
    }
}

int findProductIndex(const char* name) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(database[i].product.name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void addProduct(const char* name, int quantity) {
    int index = findProductIndex(name);
    if (index == -1) {
        strcpy(database[MAX_PRODUCTS - 1].product.name, name);
        database[MAX_PRODUCTS - 1].product.quantity = quantity;
    } else {
        database[index].product.quantity += quantity;
    }
}

void printDatabase() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        printf("Product %d: %s, Quantity: %d\n", database[i].id, database[i].product.name, database[i].product.quantity);
    }
}

int main() {
    initializeDatabase();

    addProduct("Coke", 5);
    addProduct("Pepsi", 3);
    addProduct("Coke", 2);

    printDatabase();

    return 0;
}