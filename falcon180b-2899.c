//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_SIZE];
    int num_products;
} Warehouse;

Warehouse* create_warehouse() {
    Warehouse* w = (Warehouse*) malloc(sizeof(Warehouse));
    if (w == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }
    w->num_products = 0;
    return w;
}

void destroy_warehouse(Warehouse* w) {
    free(w);
}

void add_product(Warehouse* w, char* name, int quantity, float price) {
    if (w->num_products >= MAX_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }
    Product p;
    strcpy(p.name, name);
    p.quantity = quantity;
    p.price = price;
    w->products[w->num_products++] = p;
}

void remove_product(Warehouse* w, char* name) {
    for (int i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->num_products--;
            for (int j = i; j < w->num_products; j++) {
                w->products[j] = w->products[j+1];
            }
            break;
        }
    }
}

void print_products(Warehouse* w) {
    printf("Warehouse contents:\n");
    for (int i = 0; i < w->num_products; i++) {
        printf("%s: %d units, $%.2f each\n", w->products[i].name, w->products[i].quantity, w->products[i].price);
    }
}

int main() {
    Warehouse* w = create_warehouse();
    add_product(w, "Apples", 100, 0.50);
    add_product(w, "Oranges", 50, 0.75);
    add_product(w, "Bananas", 200, 0.25);
    print_products(w);
    remove_product(w, "Apples");
    print_products(w);
    destroy_warehouse(w);
    return 0;
}