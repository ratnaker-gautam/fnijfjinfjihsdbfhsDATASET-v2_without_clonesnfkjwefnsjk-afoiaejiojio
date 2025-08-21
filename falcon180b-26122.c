//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_CATEGORIES 10
#define MAX_SUPPLIERS 20

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[50];
    int num_items;
} Category;

typedef struct {
    char name[50];
    int num_suppliers;
} Supplier;

Item items[MAX_ITEMS];
Category categories[MAX_CATEGORIES];
Supplier suppliers[MAX_SUPPLIERS];

int num_items = 0;
int num_categories = 0;
int num_suppliers = 0;

void addItem(char* name, int quantity, float price) {
    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;
    items[num_items].price = price;
    num_items++;
}

void addCategory(char* name) {
    strcpy(categories[num_categories].name, name);
    num_categories++;
}

void addSupplier(char* name) {
    strcpy(suppliers[num_suppliers].name, name);
    num_suppliers++;
}

void printItems() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: %d units, $%.2f each\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void printCategories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i].name);
    }
}

void printSuppliers() {
    printf("Suppliers:\n");
    for (int i = 0; i < num_suppliers; i++) {
        printf("%s\n", suppliers[i].name);
    }
}

int main() {
    addCategory("Electronics");
    addCategory("Clothing");
    addCategory("Books");

    addSupplier("Amazon");
    addSupplier("Walmart");
    addSupplier("Target");

    addItem("iPhone", 50, 999.99);
    addItem("Macbook Pro", 30, 1999.99);
    addItem("T-shirt", 100, 9.99);
    addItem("Harry Potter", 200, 7.99);
    addItem("The Hunger Games", 150, 9.99);

    printItems();
    printCategories();
    printSuppliers();

    return 0;
}