//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_CATEGORIES 10
#define MAX_SUPPLIERS 20
#define MAX_CUSTOMERS 50

typedef struct {
    int id;
    char name[50];
    char category[20];
    int supplier_id;
    int quantity;
    float price;
} Item;

typedef struct {
    int id;
    char name[50];
    char address[100];
    int customer_id;
} Supplier;

typedef struct {
    int id;
    char name[50];
    char address[100];
} Customer;

typedef struct {
    int id;
    char name[20];
} Category;

Item items[MAX_ITEMS];
Supplier suppliers[MAX_SUPPLIERS];
Customer customers[MAX_CUSTOMERS];
Category categories[MAX_CATEGORIES];

int num_items = 0;
int num_suppliers = 0;
int num_customers = 0;
int num_categories = 0;

void add_item(Item* new_item) {
    items[num_items] = *new_item;
    num_items++;
}

void add_supplier(Supplier* new_supplier) {
    suppliers[num_suppliers] = *new_supplier;
    num_suppliers++;
}

void add_customer(Customer* new_customer) {
    customers[num_customers] = *new_customer;
    num_customers++;
}

void add_category(Category* new_category) {
    categories[num_categories] = *new_category;
    num_categories++;
}

int main() {
    Item new_item = { 1, "Apple", "Fruits", 1, 100, 0.5 };
    add_item(&new_item);

    Supplier new_supplier = { 1, "John", "123 Main St", 1 };
    add_supplier(&new_supplier);

    Customer new_customer = { 1, "Jane", "456 Maple Ave" };
    add_customer(&new_customer);

    Category new_category = { 1, "Fruits" };
    add_category(&new_category);

    return 0;
}