//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_WAREHOUSES 10

typedef struct {
    char name[50];
    int quantity;
} Item;

typedef struct {
    char name[50];
    int capacity;
    int num_items;
    Item items[MAX_ITEMS];
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    strcpy(warehouse->name, "Default Warehouse");
    warehouse->capacity = 1000;
    warehouse->num_items = 0;
}

void addItem(Item *item, char *name, int quantity) {
    strcpy(item->name, name);
    item->quantity = quantity;
}

void addWarehouse(Warehouse *warehouses, int num_warehouses, char *name) {
    int i;
    for (i = 0; i < num_warehouses; i++) {
        if (strcmp(warehouses[i].name, name) == 0) {
            printf("Warehouse already exists.\n");
            return;
        }
    }
    strcpy(warehouses[num_warehouses].name, name);
    initializeWarehouse(&warehouses[num_warehouses]);
    num_warehouses++;
}

void displayWarehouses(Warehouse *warehouses, int num_warehouses) {
    int i;
    for (i = 0; i < num_warehouses; i++) {
        printf("Warehouse %d: %s\n", i+1, warehouses[i].name);
        printf("Capacity: %d items\n", warehouses[i].capacity);
        printf("Number of items: %d\n", warehouses[i].num_items);
        printf("\n");
    }
}

void displayItems(Item *items, int num_items) {
    int i;
    for (i = 0; i < num_items; i++) {
        printf("Item %d: %s - %d units\n", i+1, items[i].name, items[i].quantity);
    }
}

int main() {
    Warehouse warehouses[MAX_WAREHOUSES];
    int num_warehouses = 0;
    char choice;

    do {
        printf("\nWarehouse Management System\n");
        printf("1. Add warehouse\n");
        printf("2. Add item\n");
        printf("3. Display warehouses\n");
        printf("4. Display items\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                printf("Enter warehouse name: ");
                char name[50];
                scanf("%s", name);
                addWarehouse(warehouses, num_warehouses, name);
                break;
            case '2':
                int i;
                printf("Enter warehouse number: ");
                scanf("%d", &i);
                if (i >= 1 && i <= num_warehouses) {
                    printf("Enter item name: ");
                    char item_name[50];
                    scanf("%s", item_name);
                    printf("Enter item quantity: ");
                    int quantity;
                    scanf("%d", &quantity);
                    addItem(&warehouses[i-1].items[warehouses[i-1].num_items], item_name, quantity);
                    warehouses[i-1].num_items++;
                } else {
                    printf("Invalid warehouse number.\n");
                }
                break;
            case '3':
                displayWarehouses(warehouses, num_warehouses);
                break;
            case '4':
                int j;
                printf("Enter item number: ");
                scanf("%d", &j);
                if (j >= 1 && j <= warehouses[0].num_items) {
                    displayItems(&warehouses[0].items[j-1], 1);
                } else {
                    printf("Invalid item number.\n");
                }
                break;
            case '5':
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }

    } while (choice!= '5');

    return 0;
}