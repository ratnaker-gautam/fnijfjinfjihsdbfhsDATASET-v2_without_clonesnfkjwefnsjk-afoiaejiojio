//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 1000

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

Warehouse createWarehouse() {
    Warehouse w;
    w.num_products = 0;
    return w;
}

void addProduct(Warehouse* w, char* name, int quantity) {
    if (w->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }

    Product p;
    strcpy(p.name, name);
    p.quantity = quantity;

    w->products[w->num_products++] = p;
}

void removeProduct(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->num_products--;
            memmove(&(w->products[i]), &(w->products[i+1]), sizeof(Product) * (w->num_products - i));
            break;
        }
    }
}

int getProductQuantity(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            return w->products[i].quantity;
        }
    }
    return 0;
}

void printWarehouse(Warehouse* w) {
    printf("Warehouse:\n");
    printf("----------------\n");
    printf("| Product Name | Quantity |\n");
    printf("----------------\n");

    int i;
    for (i = 0; i < w->num_products; i++) {
        printf("| %-50s | %d |\n", w->products[i].name, w->products[i].quantity);
    }
}

int main() {
    Warehouse w = createWarehouse();

    addProduct(&w, "Apples", 100);
    addProduct(&w, "Oranges", 200);
    addProduct(&w, "Bananas", 300);

    printWarehouse(&w);

    removeProduct(&w, "Apples");

    printWarehouse(&w);

    int appleQuantity = getProductQuantity(&w, "Apples");
    printf("Apple quantity: %d\n", appleQuantity);

    return 0;
}