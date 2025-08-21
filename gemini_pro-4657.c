//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} item_t;

item_t warehouse[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int quantity, float price) {
    if (num_items == MAX_ITEMS) {
        printf("Error: Warehouse is full!\n");
        return;
    }

    strcpy(warehouse[num_items].name, name);
    warehouse[num_items].quantity = quantity;
    warehouse[num_items].price = price;

    num_items++;
}

void remove_item(char *name) {
    int i;

    for (i = 0; i < num_items; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            warehouse[i] = warehouse[num_items - 1];
            num_items--;
            return;
        }
    }

    printf("Error: Item not found!\n");
}

void print_warehouse() {
    int i;

    printf("Warehouse Contents:\n");
    for (i = 0; i < num_items; i++) {
        printf("%s %d %f\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
    }
}

int main() {
    add_item("Photon Blaster", 10, 999.99);
    add_item("Plasma Sword", 5, 499.99);
    add_item("Fusion Rifle", 20, 699.99);
    add_item("Nanite Repair Kit", 15, 199.99);
    add_item("EMP Grenade", 10, 299.99);

    print_warehouse();

    remove_item("Plasma Sword");
    remove_item("Non-Existent Item");

    print_warehouse();

    return 0;
}