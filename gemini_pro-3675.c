//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct product {
    char name[50];
    int quantity;
    float price;
};

struct inventory {
    struct product products[100];
    int count;
};

void add_product(struct inventory *inv, char *name, int quantity, float price) {
    strcpy(inv->products[inv->count].name, name);
    inv->products[inv->count].quantity = quantity;
    inv->products[inv->count].price = price;
    inv->count++;
}

void remove_product(struct inventory *inv, char *name) {
    int i;
    for (i = 0; i < inv->count; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->products[i] = inv->products[inv->count - 1];
            inv->count--;
            break;
        }
    }
}

void update_product(struct inventory *inv, char *name, int quantity, float price) {
    int i;
    for (i = 0; i < inv->count; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->products[i].quantity = quantity;
            inv->products[i].price = price;
            break;
        }
    }
}

void print_inventory(struct inventory *inv) {
    int i;
    for (i = 0; i < inv->count; i++) {
        printf("%s %d %f\n", inv->products[i].name, inv->products[i].quantity, inv->products[i].price);
    }
}

int main() {
    struct inventory inv;
    inv.count = 0;

    add_product(&inv, "Apple", 10, 1.0);
    add_product(&inv, "Orange", 5, 1.5);
    add_product(&inv, "Banana", 15, 2.0);

    print_inventory(&inv);

    remove_product(&inv, "Orange");

    print_inventory(&inv);

    update_product(&inv, "Apple", 20, 1.2);

    print_inventory(&inv);

    return 0;
}