//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_SIZE];
    int size;
} Warehouse;

Warehouse createWarehouse() {
    Warehouse w;
    w.size = 0;
    return w;
}

void addProduct(Warehouse* w, char* name, int quantity, float price) {
    if (w->size >= MAX_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }
    strcpy(w->products[w->size].name, name);
    w->products[w->size].quantity = quantity;
    w->products[w->size].price = price;
    w->size++;
}

void removeProduct(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->size--;
            memmove(&w->products[i], &w->products[i+1], sizeof(Product) * (w->size - i - 1));
            break;
        }
    }
}

void printWarehouse(Warehouse w) {
    printf("Warehouse:\n");
    printf("--------------------\n");
    printf("| Name | Quantity | Price |\n");
    printf("--------------------\n");
    int i;
    for (i = 0; i < w.size; i++) {
        printf("| %s | %d | %.2f |\n", w.products[i].name, w.products[i].quantity, w.products[i].price);
    }
    printf("--------------------\n");
}

int main() {
    Warehouse w = createWarehouse();
    addProduct(&w, "Apples", 100, 0.5);
    addProduct(&w, "Oranges", 50, 0.8);
    printWarehouse(w);
    removeProduct(&w, "Apples");
    printWarehouse(w);
    return 0;
}