//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200
#define MAX_CATEGORY_LENGTH 50
#define MAX_QUANTITY 1000
#define MAX_PRICE 1000000
#define MAX_SUPPLIERS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    int quantity;
    double price;
    int supplier_id;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
} Supplier;

Item items[MAX_ITEMS];
Supplier suppliers[MAX_SUPPLIERS];

int num_items = 0;
int num_suppliers = 0;

int add_item(char* name, char* description, char* category, int quantity, double price, int supplier_id) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return -1;
    }

    strcpy(items[num_items].name, name);
    strcpy(items[num_items].description, description);
    strcpy(items[num_items].category, category);
    items[num_items].quantity = quantity;
    items[num_items].price = price;
    items[num_items].supplier_id = supplier_id;

    num_items++;

    return 0;
}

int add_supplier(char* name, int id) {
    if (num_suppliers >= MAX_SUPPLIERS) {
        printf("Error: Maximum number of suppliers reached.\n");
        return -1;
    }

    strcpy(suppliers[num_suppliers].name, name);
    suppliers[num_suppliers].id = id;

    num_suppliers++;

    return 0;
}

int main() {
    add_supplier("Supplier 1", 1);
    add_supplier("Supplier 2", 2);

    add_item("Item 1", "Description 1", "Category 1", 10, 100.0, 1);
    add_item("Item 2", "Description 2", "Category 2", 20, 200.0, 2);

    printf("Number of items: %d\n", num_items);
    printf("Number of suppliers: %d\n", num_suppliers);

    return 0;
}