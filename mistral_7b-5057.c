//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 50

typedef struct {
    int id;
    char name[ITEM_NAME_LENGTH];
    int quantity;
} Item;

Item warehouse[MAX_ITEMS];
int items_count = 0;

void add_item(int id, const char* name, int quantity) {
    if (items_count >= MAX_ITEMS) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    strncpy(warehouse[items_count].name, name, ITEM_NAME_LENGTH);
    warehouse[items_count].id = id;
    warehouse[items_count].quantity = quantity;

    items_count++;
}

bool remove_item(int id) {
    for (int i = 0; i < items_count; i++) {
        if (warehouse[i].id == id) {
            int temp_quantity = warehouse[i].quantity;
            for (int j = i; j < items_count - 1; j++) {
                warehouse[j] = warehouse[j + 1];
            }
            items_count--;
            return true;
        }
    }

    printf("Error: Item with id %d not found.\n", id);
    return false;
}

void display_inventory() {
    printf("Current warehouse inventory:\n");

    for (int i = 0; i < items_count; i++) {
        printf("Item %d: %s, Quantity: %d\n", warehouse[i].id, warehouse[i].name, warehouse[i].quantity);
    }
}

bool check_item_exists(int id) {
    for (int i = 0; i < items_count; i++) {
        if (warehouse[i].id == id) {
            return true;
        }
    }

    return false;
}

int main() {
    add_item(1, "Apples", 10);
    add_item(2, "Bananas", 20);
    add_item(3, "Oranges", 30);

    display_inventory();

    remove_item(2);
    display_inventory();

    int item_id;
    scanf("%d", &item_id);

    if (check_item_exists(item_id)) {
        printf("Item %d found.\n", item_id);
    } else {
        printf("Item %d not found.\n", item_id);
    }

    return 0;
}