//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_NAME_LENGTH 50

struct product {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
};

struct warehouse {
    struct product products[MAX_WAREHOUSE_SIZE];
    int num_products;
};

void initialize_warehouse(struct warehouse *warehouse) {
    warehouse->num_products = 0;
}

void add_product(struct warehouse *warehouse, char *name, int quantity) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }

    strcpy(warehouse->products[warehouse->num_products].name, name);
    warehouse->products[warehouse->num_products].quantity = quantity;
    warehouse->num_products++;
}

void remove_product(struct warehouse *warehouse, char *name) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->num_products--;

            if (i < warehouse->num_products) {
                memmove(&warehouse->products[i], &warehouse->products[i+1],
                        (warehouse->num_products - i) * sizeof(struct product));
            }

            break;
        }
    }
}

void display_warehouse(struct warehouse *warehouse) {
    int i;

    printf("Warehouse:\n");
    for (i = 0; i < warehouse->num_products; i++) {
        printf("%s: %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

int main() {
    struct warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_product(&warehouse, "Apples", 100);
    add_product(&warehouse, "Bananas", 50);
    add_product(&warehouse, "Oranges", 25);

    display_warehouse(&warehouse);

    remove_product(&warehouse, "Apples");

    display_warehouse(&warehouse);

    return 0;
}