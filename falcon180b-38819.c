//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_TYPES 20
#define MAX_PRODUCTS_PER_TYPE 50

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    char type[50];
    int num_products;
    Product products[MAX_PRODUCTS_PER_TYPE];
} ProductType;

typedef struct {
    int num_product_types;
    ProductType product_types[MAX_PRODUCT_TYPES];
} Warehouse;

void generateRandomProduct(Product *product) {
    char name[50];
    sprintf(name, "Product %d", rand() % MAX_PRODUCTS_PER_TYPE);
    strcpy(product->name, name);
    product->quantity = rand() % 100;
    product->price = rand() % 1000 / 10.0;
}

void generateRandomProductType(ProductType *product_type) {
    char type[50];
    sprintf(type, "Type %d", rand() % MAX_PRODUCT_TYPES);
    strcpy(product_type->type, type);
    product_type->num_products = rand() % MAX_PRODUCTS_PER_TYPE;
    for (int i = 0; i < product_type->num_products; i++) {
        generateRandomProduct(&product_type->products[i]);
    }
}

void generateRandomWarehouse(Warehouse *warehouse) {
    warehouse->num_product_types = rand() % MAX_PRODUCT_TYPES;
    for (int i = 0; i < warehouse->num_product_types; i++) {
        generateRandomProductType(&warehouse->product_types[i]);
    }
}

void printWarehouse(Warehouse *warehouse) {
    printf("Warehouse:\n");
    for (int i = 0; i < warehouse->num_product_types; i++) {
        printf("Product Type %s:\n", warehouse->product_types[i].type);
        for (int j = 0; j < warehouse->product_types[i].num_products; j++) {
            printf("\tProduct Name: %s\n", warehouse->product_types[i].products[j].name);
            printf("\tQuantity: %d\n", warehouse->product_types[i].products[j].quantity);
            printf("\tPrice: $%.2f\n\n", warehouse->product_types[i].products[j].price);
        }
    }
}

int main() {
    srand(time(NULL));
    Warehouse warehouse;
    generateRandomWarehouse(&warehouse);
    printWarehouse(&warehouse);
    return 0;
}