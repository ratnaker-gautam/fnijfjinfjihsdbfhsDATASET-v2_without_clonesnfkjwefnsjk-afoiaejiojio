//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000
#define MAX_PRICE 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Item;

void add_item(Item *items, int num_items, char *name, int quantity, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;
    items[num_items].price = price;

    num_items++;
}

void remove_item(Item *items, int num_items, char *name) {
    int i;

    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            num_items--;

            if (i < num_items) {
                memcpy(&items[i], &items[i + 1], sizeof(Item));
            }

            break;
        }
    }
}

void update_item(Item *items, int num_items, char *name, int quantity, float price) {
    int i;

    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            items[i].price = price;

            break;
        }
    }
}

void print_items(Item *items, int num_items) {
    int i;

    for (i = 0; i < num_items; i++) {
        printf("%s - %d - $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Aspirin", 100, 0.50);
    add_item(items, num_items, "Bandages", 50, 0.75);
    add_item(items, num_items, "Gauze", 25, 1.00);

    print_items(items, num_items);

    update_item(items, num_items, "Aspirin", 75, 0.60);

    print_items(items, num_items);

    remove_item(items, num_items, "Bandages");

    print_items(items, num_items);

    return 0;
}