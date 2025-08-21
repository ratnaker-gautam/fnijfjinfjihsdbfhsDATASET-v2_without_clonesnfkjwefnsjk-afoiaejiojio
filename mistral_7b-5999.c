//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#define MAX_CAPACITY 100

typedef struct {
    int type;
    int quantity;
} Inventory;

void init_inventory(Inventory *inv) {
    inv->type = -1;
    inv->quantity = 0;
}

Inventory *create_inventory(int type) {
    Inventory *inv = (Inventory *) malloc(sizeof(Inventory));
    init_inventory(inv);
    inv->type = type;
    return inv;
}

void add_product(Inventory *inv, int quantity) {
    if (inv->quantity + quantity > MAX_CAPACITY) {
        printf("Error: Cannot add more than %d units of product %d\n", MAX_CAPACITY, inv->type);
        return;
    }
    inv->quantity += quantity;
}

void remove_product(Inventory *inv, int quantity) {
    if (inv->quantity < quantity) {
        printf("Error: Cannot remove more units than available (%d)\n", inv->quantity);
        return;
    }
    inv->quantity -= quantity;
}

int check_inventory(Inventory *inv) {
    return inv->quantity;
}

int main() {
    Inventory invA = { .type = 0 };
    Inventory invB = { .type = 1 };
    Inventory invC = { .type = 2 };

    init_inventory(&invA);
    init_inventory(&invB);
    init_inventory(&invC);

    add_product(&invA, 50);
    add_product(&invB, 30);
    add_product(&invC, 20);

    printf("Product A inventory: %d units\n", check_inventory(&invA));
    printf("Product B inventory: %d units\n", check_inventory(&invB));
    printf("Product C inventory: %d units\n", check_inventory(&invC));

    remove_product(&invA, 10);
    remove_product(&invB, 15);
    remove_product(&invC, 5);

    printf("Product A inventory: %d units\n", check_inventory(&invA));
    printf("Product B inventory: %d units\n", check_inventory(&invB));
    printf("Product C inventory: %d units\n", check_inventory(&invC));

    return 0;
}