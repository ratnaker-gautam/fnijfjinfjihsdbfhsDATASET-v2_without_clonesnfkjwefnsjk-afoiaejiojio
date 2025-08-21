//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

struct item {
    char name[20];
    int quantity;
    double price;
};

struct item items[MAX_ITEMS];

void display_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d @ $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void add_item(char name[], int quantity, double price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Inventory full!\n");
}

void update_item(char name[], int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found!\n");
}

int main() {
    add_item("Apple", 10, 1.20);
    add_item("Banana", 5, 1.30);
    add_item("Orange", 7, 1.40);

    update_item("Banana", 8);

    display_items();

    return 0;
}