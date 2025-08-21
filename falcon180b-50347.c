//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 10000
#define MAX_CATEGORIES 100
#define MAX_SUPPLIERS 100
#define MAX_CUSTOMERS 1000

typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
    int category_id;
    int supplier_id;
} Product;

typedef struct {
    int id;
    char name[50];
    int is_active;
} Category;

typedef struct {
    int id;
    char name[50];
    int is_active;
} Supplier;

typedef struct {
    int id;
    char name[50];
    char address[100];
    int is_active;
} Customer;

Product products[MAX_PRODUCTS];
Category categories[MAX_CATEGORIES];
Supplier suppliers[MAX_SUPPLIERS];
Customer customers[MAX_CUSTOMERS];

int num_products = 0;
int num_categories = 0;
int num_suppliers = 0;
int num_customers = 0;

void add_product(Product* product) {
    num_products++;
    products[num_products - 1] = *product;
}

void add_category(Category* category) {
    num_categories++;
    categories[num_categories - 1] = *category;
}

void add_supplier(Supplier* supplier) {
    num_suppliers++;
    suppliers[num_suppliers - 1] = *supplier;
}

void add_customer(Customer* customer) {
    num_customers++;
    customers[num_customers - 1] = *customer;
}

int main() {
    Product product1 = { 1, "Product 1", 10.0, 100, 1, 1 };
    add_product(&product1);

    Category category1 = { 1, "Category 1", 1 };
    add_category(&category1);

    Supplier supplier1 = { 1, "Supplier 1", 1 };
    add_supplier(&supplier1);

    Customer customer1 = { 1, "Customer 1", "123 Main St", 1 };
    add_customer(&customer1);

    return 0;
}