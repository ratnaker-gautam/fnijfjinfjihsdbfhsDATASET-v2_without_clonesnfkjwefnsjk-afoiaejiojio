//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
    int value;
} Item;

Item items[MAX_ITEMS];
int num_items = 0;

void add_item(char* name, int quantity, int value) {
    if (num_items >= MAX_ITEMS) {
        printf("Warehouse is full.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;
    items[num_items].value = value;

    num_items++;
}

void remove_item(int index) {
    if (index < 0 || index >= num_items) {
        printf("Invalid item index.\n");
        return;
    }

    num_items--;

    for (int i = index; i < num_items; i++) {
        items[i] = items[i+1];
    }
}

void display_items() {
    printf("Items in the warehouse:\n");

    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - %d units - $%d\n", i+1, items[i].name, items[i].quantity, items[i].value);
    }
}

int main() {
    add_item("Water", 100, 10);
    add_item("Food", 50, 20);
    add_item("Ammunition", 25, 30);

    display_items();

    remove_item(1);

    display_items();

    return 0;
}