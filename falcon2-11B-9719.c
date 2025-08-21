//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char item[50];
    int quantity;
    float cost_per_unit;
} InventoryItem;

typedef struct {
    char name[50];
    InventoryItem items[10];
    int num_items;
} Warehouse;

void add_item(Warehouse* w, const char* item, int quantity, float cost_per_unit) {
    w->items[w->num_items].quantity = quantity;
    w->items[w->num_items].cost_per_unit = cost_per_unit;
    strncpy(w->items[w->num_items].item, item, sizeof(w->items[w->num_items].item));
    w->num_items++;
}

void remove_item(Warehouse* w, const char* item, int quantity) {
    for (int i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].item, item) == 0) {
            w->items[i].quantity -= quantity;
            if (w->items[i].quantity <= 0) {
                memmove(&w->items[i], &w->items[i + 1], (w->num_items - i - 1) * sizeof(InventoryItem));
                w->num_items--;
                break;
            }
            break;
        }
    }
}

void print_inventory(Warehouse* w) {
    for (int i = 0; i < w->num_items; i++) {
        printf("%s: %d units @ $%.2f per unit\n", w->items[i].item, w->items[i].quantity, w->items[i].cost_per_unit);
    }
}

int main() {
    Warehouse w;
    strncpy(w.name, "Happy Warehouse", sizeof(w.name));

    add_item(&w, "Widget A", 100, 5.00);
    add_item(&w, "Widget B", 50, 7.50);
    add_item(&w, "Widget C", 75, 3.75);

    printf("Inventory: \n");
    print_inventory(&w);

    remove_item(&w, "Widget B", 25);

    printf("Inventory after removing 25 Widget B: \n");
    print_inventory(&w);

    return 0;
}