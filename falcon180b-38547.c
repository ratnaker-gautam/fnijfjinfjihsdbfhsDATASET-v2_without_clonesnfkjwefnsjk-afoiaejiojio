//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 1000

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

Product warehouse[MAX_WAREHOUSE_SIZE];
int warehouse_size = 0;

void add_product(Product product) {
    if (warehouse_size >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }

    strcpy(warehouse[warehouse_size].name, product.name);
    warehouse[warehouse_size].quantity = product.quantity;
    warehouse_size++;
}

void remove_product(char* product_name) {
    int i;
    for (i = 0; i < warehouse_size; i++) {
        if (strcmp(warehouse[i].name, product_name) == 0) {
            warehouse_size--;
            memmove(&warehouse[i], &warehouse[i+1], sizeof(Product) * (warehouse_size - i));
            break;
        }
    }
}

void print_warehouse() {
    int i;
    for (i = 0; i < warehouse_size; i++) {
        printf("%s - %d\n", warehouse[i].name, warehouse[i].quantity);
    }
}

int main() {
    add_product((Product) {"Apples", 100});
    add_product((Product) {"Oranges", 200});
    add_product((Product) {"Bananas", 300});

    print_warehouse();

    remove_product("Apples");

    print_warehouse();

    return 0;
}