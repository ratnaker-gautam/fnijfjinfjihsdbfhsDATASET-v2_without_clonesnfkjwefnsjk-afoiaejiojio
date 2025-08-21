//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int quantity;
} Item;

typedef struct {
    char name[50];
    int capacity;
    int current_quantity;
    Item items[100];
} Warehouse;

void initialize_warehouse(Warehouse *warehouse) {
    strcpy(warehouse->name, "Default Warehouse");
    warehouse->capacity = 1000;
    warehouse->current_quantity = 0;
    for (int i = 0; i < 100; i++) {
        warehouse->items[i].id = -1;
        warehouse->items[i].quantity = 0;
    }
}

void add_item(Warehouse *warehouse, int id, char *name, int quantity) {
    for (int i = 0; i < 100; i++) {
        if (warehouse->items[i].id == -1) {
            warehouse->items[i].id = id;
            strcpy(warehouse->items[i].name, name);
            warehouse->items[i].quantity = quantity;
            warehouse->current_quantity += quantity;
            return;
        }
    }
    printf("Warehouse is full.\n");
}

void remove_item(Warehouse *warehouse, int id) {
    for (int i = 0; i < 100; i++) {
        if (warehouse->items[i].id == id) {
            warehouse->items[i].id = -1;
            warehouse->items[i].quantity = 0;
            warehouse->current_quantity -= warehouse->items[i].quantity;
            return;
        }
    }
    printf("Item not found.\n");
}

void display_warehouse(Warehouse *warehouse) {
    printf("Warehouse Name: %s\n", warehouse->name);
    printf("Capacity: %d\n", warehouse->capacity);
    printf("Current Quantity: %d\n", warehouse->current_quantity);
    printf("Items:\n");
    for (int i = 0; i < 100; i++) {
        if (warehouse->items[i].id!= -1) {
            printf("ID: %d\n", warehouse->items[i].id);
            printf("Name: %s\n", warehouse->items[i].name);
            printf("Quantity: %d\n", warehouse->items[i].quantity);
        }
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    int choice, id, quantity;
    char name[50];

    do {
        printf("1. Add item\n");
        printf("2. Remove item\n");
        printf("3. Display warehouse\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter item ID: ");
            scanf("%d", &id);
            printf("Enter item name: ");
            scanf("%s", name);
            printf("Enter item quantity: ");
            scanf("%d", &quantity);
            add_item(&warehouse, id, name, quantity);
            break;
        case 2:
            printf("Enter item ID: ");
            scanf("%d", &id);
            remove_item(&warehouse, id);
            break;
        case 3:
            display_warehouse(&warehouse);
            break;
        case 4:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}