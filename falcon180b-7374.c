//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_SIZE];
    int size;
} Store;

void addProduct(Store* store, Product product) {
    if (store->size < MAX_SIZE) {
        strcpy(store->products[store->size].name, product.name);
        store->products[store->size].quantity = product.quantity;
        store->products[store->size].price = product.price;
        store->size++;
    } else {
        printf("Store is full. ");
    }
}

void removeProduct(Store* store, char* name) {
    int i;
    for (i = 0; i < store->size; i++) {
        if (strcmp(store->products[i].name, name) == 0) {
            store->size--;
            break;
        }
    }
}

void displayProducts(Store* store) {
    printf("Name\tQuantity\tPrice\n");
    for (int i = 0; i < store->size; i++) {
        printf("%s\t%d\t%.2f\n", store->products[i].name, store->products[i].quantity, store->products[i].price);
    }
}

int main() {
    Store store;
    store.size = 0;

    addProduct(&store, (Product) {"Paracetamol", 100, 5.50});
    addProduct(&store, (Product) {"Ibuprofen", 50, 3.00});
    addProduct(&store, (Product) {"Aspirin", 75, 2.50});

    displayProducts(&store);

    removeProduct(&store, "Paracetamol");

    displayProducts(&store);

    return 0;
}