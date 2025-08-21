//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000

struct item {
    char name[50];
    double price;
    int quantity;
};

void add_item(struct item *items, int num_items, char *name, double price, int quantity) {
    if (num_items == MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    items[num_items].quantity = quantity;

    num_items++;
}

void remove_item(struct item *items, int *num_items, char *name) {
    int i;

    for (i = 0; i < *num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            memmove(&items[i], &items[i + 1], (*num_items - i - 1) * sizeof(struct item));
            (*num_items)--;
            break;
        }
    }
}

void calculate_total(struct item *items, int num_items) {
    double total = 0.0;

    printf("Item\tPrice\tQuantity\tTotal\n");

    for (int i = 0; i < num_items; i++) {
        printf("%s\t%.2f\t%d\t%.2f\n", items[i].name, items[i].price, items[i].quantity, items[i].price * items[i].quantity);
        total += items[i].price * items[i].quantity;
    }

    printf("\nTotal: %.2f\n", total);
}

int main() {
    struct item items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Apple", 1.00, 10);
    add_item(items, num_items, "Banana", 0.50, 20);
    add_item(items, num_items, "Orange", 0.75, 5);

    calculate_total(items, num_items);

    remove_item(items, &num_items, "Banana");

    calculate_total(items, num_items);

    return 0;
}