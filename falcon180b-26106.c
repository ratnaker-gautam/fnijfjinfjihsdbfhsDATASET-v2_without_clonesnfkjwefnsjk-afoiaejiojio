//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CATEGORIES 10
#define MAX_SUPPLIERS 20
#define MAX_ORDERS 50
#define MAX_ORDER_ITEMS 100

typedef struct {
    char code[20];
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    char name[50];
} Category;

typedef struct {
    char name[50];
    char address[100];
} Supplier;

typedef struct {
    char code[20];
    char name[50];
    int quantity;
    float price;
} OrderItem;

typedef struct {
    int orderId;
    int numItems;
    OrderItem items[MAX_ORDER_ITEMS];
} Order;

Product products[MAX_PRODUCTS];
Category categories[MAX_CATEGORIES];
Supplier suppliers[MAX_SUPPLIERS];
Order orders[MAX_ORDERS];

int numProducts = 0;
int numCategories = 0;
int numSuppliers = 0;
int numOrders = 0;

void addProduct(Product p) {
    products[numProducts++] = p;
}

void addCategory(Category c) {
    categories[numCategories++] = c;
}

void addSupplier(Supplier s) {
    suppliers[numSuppliers++] = s;
}

void addOrder(Order o) {
    orders[numOrders++] = o;
}

int main() {
    // Add some sample data
    addProduct((Product) {"P001", "Apple", 100, 0.5});
    addProduct((Product) {"P002", "Banana", 50, 0.3});
    addProduct((Product) {"P003", "Orange", 200, 0.7});

    addCategory((Category) {"Fruits"});
    addCategory((Category) {"Vegetables"});

    addSupplier((Supplier) {"S001", "ABC Farm", "123 Main St"});
    addSupplier((Supplier) {"S002", "XYZ Market", "456 Elm St"});

    addOrder((Order) {1, 1, (OrderItem) {"P001", "Apple", 10, 0.5}});
    addOrder((Order) {2, 2, (OrderItem) {"P002", "Banana", 20, 0.3}, (OrderItem) {"P003", "Orange", 30, 0.7}});

    return 0;
}