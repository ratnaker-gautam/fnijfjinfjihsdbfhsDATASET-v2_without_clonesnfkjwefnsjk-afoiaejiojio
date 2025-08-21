//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
} Item;

Item items[MAX_ITEMS];
int num_items = 0;

void add_item(const char* name, int quantity) {
    Item item;
    strcpy(item.name, name);
    item.quantity = quantity;
    items[num_items] = item;
    num_items++;
}

void remove_item(const char* name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            strcpy(items[i].name, "Removed");
            items[i].quantity = -1;
            num_items--;
            break;
        }
    }
}

void print_inventory() {
    int i;
    printf("Current Inventory:\n");
    for (i = 0; i < num_items; i++) {
        if (items[i].quantity < 0) {
            printf("- %s\n", items[i].name);
        } else {
            printf("%s - %d\n", items[i].name, items[i].quantity);
        }
    }
}

int main() {
    add_item("Widgets", 10);
    add_item("Gizmos", 5);
    add_item("Thingamabobs", 20);

    printf("Initial Inventory:\n");
    print_inventory();

    remove_item("Widgets");

    printf("Updated Inventory:\n");
    print_inventory();

    return 0;
}