//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_WAREHOUSE_SIZE 1000

typedef struct product {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct warehouse {
    Product products[MAX_WAREHOUSE_SIZE];
    int size;
} Warehouse;

void initializeWarehouse(Warehouse* w) {
    w->size = 0;
}

int addProduct(Warehouse* w, Product p) {
    if (w->size >= MAX_WAREHOUSE_SIZE) {
        return -1;
    }
    w->products[w->size++] = p;
    return 0;
}

int removeProduct(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->size--;
            return i;
        }
    }
    return -1;
}

int updateProductQuantity(Warehouse* w, char* name, int quantity) {
    int index = removeProduct(w, name);
    if (index!= -1) {
        w->products[index].quantity = quantity;
        addProduct(w, w->products[index]);
        return 0;
    }
    return -1;
}

void displayWarehouse(Warehouse* w) {
    printf("Warehouse:\n");
    printf("Size: %d\n", w->size);
    printf("Products:\n");
    int i;
    for (i = 0; i < w->size; i++) {
        printf("Name: %s\n", w->products[i].name);
        printf("Quantity: %d\n", w->products[i].quantity);
        printf("Price: $.2f\n\n", w->products[i].price);
    }
}

int main() {
    Warehouse w;
    initializeWarehouse(&w);

    Product p1 = {"Apple", 100, 0.5};
    Product p2 = {"Banana", 50, 0.3};
    Product p3 = {"Orange", 25, 0.7};

    addProduct(&w, p1);
    addProduct(&w, p2);
    addProduct(&w, p3);

    displayWarehouse(&w);

    updateProductQuantity(&w, "Apple", 75);

    displayWarehouse(&w);

    removeProduct(&w, "Banana");

    displayWarehouse(&w);

    return 0;
}