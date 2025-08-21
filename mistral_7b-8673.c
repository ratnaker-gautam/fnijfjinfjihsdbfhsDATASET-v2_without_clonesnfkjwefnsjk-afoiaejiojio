//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 50
#define MAX_WAREHOUSE 10
#define MAX_STACK_SIZE 100

typedef struct {
    char name[50];
    int quantity;
} Product;

typedef struct {
    int id;
    Product products[MAX_STACK_SIZE];
    int top;
} Warehouse;

void push_product(Warehouse *warehouse, Product product) {
    if (warehouse->top == MAX_STACK_SIZE) {
        printf("Warehouse is full! Cannot add product.\n");
        return;
    }
    strcpy(warehouse->products[warehouse->top].name, product.name);
    warehouse->products[warehouse->top].quantity = product.quantity;
    warehouse->top++;
}

Product pop_product(Warehouse *warehouse) {
    if (warehouse->top == -1) {
        printf("Warehouse is empty! Cannot remove product.\n");
        Product empty_product;
        return empty_product;
    }
    Product product = warehouse->products[warehouse->top--];
    return product;
}

void display_warehouse(Warehouse warehouse) {
    if (warehouse.top == -1) {
        printf("Warehouse is empty!\n");
        return;
    }
    printf("\nWarehouse Contents:\n");
    for (int i = 0; i <= warehouse.top; i++) {
        printf("%s : %d\n", warehouse.products[i].name, warehouse.products[i].quantity);
    }
}

int main() {
    Warehouse my_warehouse;
    my_warehouse.id = 1;
    my_warehouse.top = -1;

    Product apple = {"Apple", 100};
    Product banana = {"Banana", 50};
    Product orange = {"Orange", 75};

    printf("Adding apples to the warehouse...\n");
    push_product(&my_warehouse, apple);

    printf("Adding bananas to the warehouse...\n");
    push_product(&my_warehouse, banana);

    printf("Adding oranges to the warehouse...\n");
    push_product(&my_warehouse, orange);

    printf("Displaying the warehouse contents...\n");
    display_warehouse(my_warehouse);

    printf("Removing apples from the warehouse...\n");
    Product removed_apple = pop_product(&my_warehouse);

    printf("Displaying the updated warehouse contents...\n");
    display_warehouse(my_warehouse);

    return 0;
}