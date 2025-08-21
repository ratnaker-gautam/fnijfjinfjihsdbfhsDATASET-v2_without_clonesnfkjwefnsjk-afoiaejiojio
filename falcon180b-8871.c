//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} product;

typedef struct {
    product item[MAX_SIZE];
    int size;
} warehouse;

void init_warehouse(warehouse *w) {
    w->size = 0;
}

void add_product(warehouse *w, product p) {
    if (w->size >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    w->item[w->size++] = p;
}

void display_warehouse(warehouse w) {
    printf("Warehouse:\n");
    for (int i = 0; i < w.size; i++) {
        printf("%s %d $%.2f\n", w.item[i].name, w.item[i].quantity, w.item[i].price);
    }
}

int main() {
    warehouse my_warehouse;
    init_warehouse(&my_warehouse);

    product p1 = {"Apple", 100, 0.50};
    product p2 = {"Banana", 50, 0.25};
    product p3 = {"Cherry", 25, 0.75};

    add_product(&my_warehouse, p1);
    add_product(&my_warehouse, p2);
    add_product(&my_warehouse, p3);

    display_warehouse(my_warehouse);

    return 0;
}