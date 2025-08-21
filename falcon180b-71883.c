//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEM_TYPES 10
#define MAX_ITEMS 100
#define MAX_WAREHOUSES 5
#define DAYS_IN_A_WEEK 7

typedef struct {
    char name[50];
    int quantity;
    int price;
} Item;

typedef struct {
    char name[50];
    int capacity;
    int items_stored;
    Item items[MAX_ITEMS];
} Warehouse;

typedef struct {
    char name[50];
    int num_warehouses;
    Warehouse warehouses[MAX_WAREHOUSES];
} Company;

void generate_random_item(Item* item) {
    strcpy(item->name, "Random Item");
    item->quantity = rand() % 1000;
    item->price = rand() % 100;
}

void generate_random_warehouse(Warehouse* warehouse) {
    strcpy(warehouse->name, "Random Warehouse");
    warehouse->capacity = rand() % 10000;
    warehouse->items_stored = 0;
}

void generate_random_company(Company* company) {
    strcpy(company->name, "Random Company");
    company->num_warehouses = rand() % MAX_WAREHOUSES;

    for (int i = 0; i < company->num_warehouses; i++) {
        generate_random_warehouse(&company->warehouses[i]);
    }
}

void print_item(Item item) {
    printf("Name: %s\n", item.name);
    printf("Quantity: %d\n", item.quantity);
    printf("Price: $%d\n", item.price);
}

void print_warehouse(Warehouse warehouse) {
    printf("Name: %s\n", warehouse.name);
    printf("Capacity: %d\n", warehouse.capacity);
    printf("Items Stored: %d\n", warehouse.items_stored);

    printf("\nItems:\n");

    for (int i = 0; i < warehouse.items_stored; i++) {
        print_item(warehouse.items[i]);
    }
}

void print_company(Company company) {
    printf("Name: %s\n", company.name);
    printf("Number of Warehouses: %d\n", company.num_warehouses);

    printf("\nWarehouses:\n");

    for (int i = 0; i < company.num_warehouses; i++) {
        print_warehouse(company.warehouses[i]);
    }
}

int main() {
    srand(time(NULL));

    Company company;
    generate_random_company(&company);
    print_company(company);

    return 0;
}