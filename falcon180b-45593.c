//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[MAX_SIZE];
    int quantity;
    int price;
} Product;

typedef struct {
    int capacity;
    int current_size;
    Product products[MAX_SIZE];
} Warehouse;

void initialize_warehouse(Warehouse* w) {
    w->capacity = MAX_SIZE;
    w->current_size = 0;
}

void add_product(Warehouse* w, Product p) {
    if (w->current_size >= w->capacity) {
        printf("Warehouse is full. Cannot add product.\n");
        return;
    }
    w->products[w->current_size++] = p;
}

void remove_product(Warehouse* w, int id) {
    int i;
    for (i = 0; i < w->current_size; i++) {
        if (w->products[i].id == id) {
            w->current_size--;
            printf("Product removed successfully.\n");
            return;
        }
    }
    printf("Product not found.\n");
}

void display_products(Warehouse* w) {
    int i;
    printf("Warehouse Contents:\n");
    for (i = 0; i < w->current_size; i++) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: %d\n", w->products[i].id, w->products[i].name, w->products[i].quantity, w->products[i].price);
    }
}

int main() {
    Warehouse w;
    initialize_warehouse(&w);
    add_product(&w, (Product){1, "Apple", 10, 100});
    add_product(&w, (Product){2, "Orange", 5, 80});
    display_products(&w);
    remove_product(&w, 1);
    display_products(&w);
    return 0;
}