//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
    int location;
} product;

typedef struct {
    product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} warehouse;

warehouse init_warehouse() {
    warehouse w;
    w.num_products = 0;
    return w;
}

void add_product(warehouse* w, char* name, int quantity) {
    product p;
    strcpy(p.name, name);
    p.quantity = quantity;
    p.location = w->num_products;
    w->products[w->num_products++] = p;
}

void print_warehouse(warehouse w) {
    printf("Warehouse:\n");
    for (int i = 0; i < w.num_products; i++) {
        printf("%s, %d units at location %d\n", w.products[i].name, w.products[i].quantity, w.products[i].location);
    }
}

void move_product(warehouse* w, char* name, int new_location) {
    for (int i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->products[i].location = new_location;
            printf("%s moved to location %d.\n", name, new_location);
            return;
        }
    }
    printf("%s not found in the warehouse.\n", name);
}

void remove_product(warehouse* w, char* name) {
    for (int i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->num_products--;
            for (int j = i; j < w->num_products; j++) {
                w->products[j] = w->products[j+1];
            }
            printf("%s removed from the warehouse.\n", name);
            return;
        }
    }
    printf("%s not found in the warehouse.\n", name);
}

int main() {
    warehouse w = init_warehouse();
    add_product(&w, "Apples", 100);
    add_product(&w, "Oranges", 200);
    print_warehouse(w);
    move_product(&w, "Apples", 3);
    print_warehouse(w);
    remove_product(&w, "Oranges");
    print_warehouse(w);
    return 0;
}