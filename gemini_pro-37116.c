//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct warehouse {
    char name[50];
    int capacity;
    int inventory;
};

void add_item(struct warehouse *w, char *item, int quantity) {
    if (w->inventory + quantity > w->capacity) {
        printf("Warehouse is full! Cannot add %s.\n", item);
        return;
    }

    w->inventory += quantity;
    printf("%s added to the warehouse.\n", item);
}

void remove_item(struct warehouse *w, char *item, int quantity) {
    if (w->inventory < quantity) {
        printf("Not enough %s in the warehouse.\n", item);
        return;
    }

    w->inventory -= quantity;
    printf("%s removed from the warehouse.\n", item);
}

void print_warehouse(struct warehouse *w) {
    printf("Warehouse: %s\n", w->name);
    printf("Capacity: %d\n", w->capacity);
    printf("Inventory: %d\n", w->inventory);
}

int main() {
    struct warehouse w1;
    strcpy(w1.name, "Main Warehouse");
    w1.capacity = 1000;
    w1.inventory = 500;

    add_item(&w1, "Apples", 100);
    add_item(&w1, "Bananas", 200);
    add_item(&w1, "Oranges", 300);

    print_warehouse(&w1);

    remove_item(&w1, "Apples", 50);
    remove_item(&w1, "Bananas", 100);

    print_warehouse(&w1);

    return 0;
}