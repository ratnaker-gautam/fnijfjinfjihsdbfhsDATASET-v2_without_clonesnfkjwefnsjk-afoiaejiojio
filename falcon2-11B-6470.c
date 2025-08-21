//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

struct item {
    char name[50];
    int quantity;
};

struct item items[MAX_ITEMS];

void add_item(char *name, int quantity) {
    if (items[0].quantity >= MAX_ITEMS) {
        printf("Inventory is full!\n");
        return;
    }

    items[0].quantity += quantity;
    strcpy(items[0].name, name);
}

void remove_item(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity -= 1;
            if (items[i].quantity <= 0) {
                items[i].quantity = 0;
            }
        }
    }
}

void display_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s: %d\n", items[i].name, items[i].quantity);
    }
}

int main() {
    add_item("Apple", 10);
    add_item("Banana", 5);
    add_item("Orange", 3);
    display_items();

    remove_item("Banana");
    display_items();

    return 0;
}