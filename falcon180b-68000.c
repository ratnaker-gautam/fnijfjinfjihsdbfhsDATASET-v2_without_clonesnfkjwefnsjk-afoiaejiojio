//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_ORDERS 1000

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    int id;
    char name[50];
    int quantity;
    float total_price;
} Order;

Product products[MAX_PRODUCTS];
Order orders[MAX_ORDERS];

int num_products = 0;
int num_orders = 0;

void addProduct(Product* product) {
    products[num_products] = *product;
    num_products++;
}

void addOrder(Order* order) {
    orders[num_orders] = *order;
    num_orders++;
}

void printProducts() {
    for (int i = 0; i < num_products; i++) {
        printf("%d - %s - %d - $%.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
}

void printOrders() {
    for (int i = 0; i < num_orders; i++) {
        printf("%d - %s - %d - $%.2f\n", orders[i].id, orders[i].name, orders[i].quantity, orders[i].total_price);
    }
}

int main() {
    addProduct(&(Product){1, "Apple", 100, 0.50});
    addProduct(&(Product){2, "Banana", 200, 0.25});
    addProduct(&(Product){3, "Orange", 300, 0.75});

    addOrder(&(Order){1, "Order 1", 50, 0.00});
    addOrder(&(Order){2, "Order 2", 100, 0.00});
    addOrder(&(Order){3, "Order 3", 150, 0.00});

    printf("Initial products:\n");
    printProducts();

    printf("\nInitial orders:\n");
    printOrders();

    updateOrderQuantities();

    printf("\nUpdated order quantities:\n");
    printOrders();

    return 0;
}

void updateOrderQuantities() {
    for (int i = 0; i < num_orders; i++) {
        int product_id = orders[i].id;
        int quantity = orders[i].quantity;

        for (int j = 0; j < num_products; j++) {
            if (products[j].id == product_id) {
                products[j].quantity -= quantity;
                break;
            }
        }

        orders[i].total_price = quantity * products[product_id].price;
    }
}