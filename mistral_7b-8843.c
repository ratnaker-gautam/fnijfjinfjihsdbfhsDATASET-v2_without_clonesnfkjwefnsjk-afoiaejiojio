//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    int location;
} Item;

Item warehouse[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int qty, int loc) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Warehouse is full.\n");
        return;
    }
    strcpy(warehouse[num_items].name, name);
    warehouse[num_items].quantity = qty;
    warehouse[num_items].location = loc;
    num_items++;
}

void remove_item(char *name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            memmove(&warehouse[i], &warehouse[i+1], sizeof(Item) * (num_items - i - 1));
            num_items--;
            return;
        }
    }
    printf("Error: Item not found in the warehouse.\n");
}

void display_warehouse() {
    int i;
    printf("Items in the warehouse:\n");
    for (i = 0; i < num_items; i++) {
        printf("%s, Quantity: %d, Location: %d\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].location);
    }
}

int main() {
    add_item("Apple", 10, 1);
    add_item("Banana", 20, 2);
    add_item("Orange", 5, 3);

    display_warehouse();

    remove_item("Banana");

    display_warehouse();

    return 0;
}