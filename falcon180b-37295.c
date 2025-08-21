//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

//Define the max capacity of the warehouse
#define MAX_CAPACITY 1000

//Define the structure of an item in the warehouse
typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

//Define the structure of the warehouse
typedef struct Warehouse {
    Item items[MAX_CAPACITY];
    int numItems;
} Warehouse;

//Function to initialize the warehouse
void initWarehouse(Warehouse* warehouse) {
    warehouse->numItems = 0;
}

//Function to add an item to the warehouse
void addItem(Warehouse* warehouse, char* name, int quantity, float price) {
    if (warehouse->numItems >= MAX_CAPACITY) {
        printf("Warehouse is full!\n");
        return;
    }

    strcpy(warehouse->items[warehouse->numItems].name, name);
    warehouse->items[warehouse->numItems].quantity = quantity;
    warehouse->items[warehouse->numItems].price = price;
    warehouse->numItems++;
}

//Function to remove an item from the warehouse
void removeItem(Warehouse* warehouse, char* name) {
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->numItems--;
            break;
        }
    }
}

//Function to display the contents of the warehouse
void displayWarehouse(Warehouse* warehouse) {
    printf("Warehouse Contents:\n");
    printf("---------------------\n");
    printf("Item Name\tQuantity\tPrice\n");

    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        printf("%s\t%d\t%.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

//Main function
int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, "Swords", 50, 10.00);
    addItem(&warehouse, "Shields", 30, 5.00);
    addItem(&warehouse, "Armor", 20, 20.00);

    displayWarehouse(&warehouse);

    removeItem(&warehouse, "Swords");

    displayWarehouse(&warehouse);

    return 0;
}