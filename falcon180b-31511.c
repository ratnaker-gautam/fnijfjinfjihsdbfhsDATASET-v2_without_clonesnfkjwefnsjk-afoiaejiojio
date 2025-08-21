//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CATEGORIES 10
#define MAX_SUPPLIERS 10
#define MAX_CUSTOMERS 100

typedef struct {
    char name[50];
    int id;
    int quantity;
    float price;
    int category_id;
    int supplier_id;
} Product;

typedef struct {
    char name[50];
    int id;
    int balance;
    float credit_limit;
} Customer;

typedef struct {
    char name[50];
    int id;
    int balance;
} Supplier;

typedef struct {
    char name[50];
    int id;
} Category;

Product products[MAX_PRODUCTS];
Category categories[MAX_CATEGORIES];
Supplier suppliers[MAX_SUPPLIERS];
Customer customers[MAX_CUSTOMERS];

int num_products = 0;
int num_categories = 0;
int num_suppliers = 0;
int num_customers = 0;

void add_product(char* name, int id, int quantity, float price, int category_id, int supplier_id) {
    products[num_products].name[0] = '\0';
    strcpy(products[num_products].name, name);
    products[num_products].id = id;
    products[num_products].quantity = quantity;
    products[num_products].price = price;
    products[num_products].category_id = category_id;
    products[num_products].supplier_id = supplier_id;
    num_products++;
}

void add_category(char* name, int id) {
    categories[num_categories].name[0] = '\0';
    strcpy(categories[num_categories].name, name);
    categories[num_categories].id = id;
    num_categories++;
}

void add_supplier(char* name, int id) {
    suppliers[num_suppliers].name[0] = '\0';
    strcpy(suppliers[num_suppliers].name, name);
    suppliers[num_suppliers].id = id;
    num_suppliers++;
}

void add_customer(char* name, int id, int balance, float credit_limit) {
    customers[num_customers].name[0] = '\0';
    strcpy(customers[num_customers].name, name);
    customers[num_customers].id = id;
    customers[num_customers].balance = balance;
    customers[num_customers].credit_limit = credit_limit;
    num_customers++;
}

int main() {
    add_category("Electronics", 1);
    add_category("Clothing", 2);
    add_supplier("Samsung", 1);
    add_supplier("Apple", 2);
    add_customer("John Doe", 1, 1000, 5000);

    return 0;
}