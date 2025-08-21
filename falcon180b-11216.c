//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_ORDERS 100
#define MAX_ORDER_ITEMS 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    int id;
    int customerId;
    int orderDate;
    int status;
} Order;

typedef struct {
    int orderId;
    int productId;
    int quantity;
} OrderItem;

Product products[MAX_PRODUCTS];
Order orders[MAX_ORDERS];
OrderItem orderItems[MAX_ORDER_ITEMS];

int numProducts = 0;
int numOrders = 0;
int numOrderItems = 0;

void addProduct(Product* product) {
    if(numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }
    numProducts++;
    products[numProducts-1] = *product;
}

void addOrder(Order* order) {
    if(numOrders >= MAX_ORDERS) {
        printf("Error: Maximum number of orders reached.\n");
        return;
    }
    numOrders++;
    orders[numOrders-1] = *order;
}

void addOrderItem(OrderItem* orderItem) {
    if(numOrderItems >= MAX_ORDER_ITEMS) {
        printf("Error: Maximum number of order items reached.\n");
        return;
    }
    numOrderItems++;
    orderItems[numOrderItems-1] = *orderItem;
}

void printProducts() {
    printf("Products:\n");
    for(int i=0; i<numProducts; i++) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
}

void printOrders() {
    printf("Orders:\n");
    for(int i=0; i<numOrders; i++) {
        printf("ID: %d, Customer ID: %d, Order Date: %d, Status: %d\n", orders[i].id, orders[i].customerId, orders[i].orderDate, orders[i].status);
    }
}

void printOrderItems() {
    printf("Order Items:\n");
    for(int i=0; i<numOrderItems; i++) {
        printf("Order ID: %d, Product ID: %d, Quantity: %d\n", orderItems[i].orderId, orderItems[i].productId, orderItems[i].quantity);
    }
}

int main() {
    // Add products
    Product p1 = {1, "Product 1", 100, 10.00};
    Product p2 = {2, "Product 2", 200, 20.00};
    addProduct(&p1);
    addProduct(&p2);

    // Add orders
    Order o1 = {1, 1, 20220101, 1};
    Order o2 = {2, 2, 20220102, 2};
    addOrder(&o1);
    addOrder(&o2);

    // Add order items
    OrderItem oi1 = {1, 1, 10};
    OrderItem oi2 = {2, 2, 20};
    addOrderItem(&oi1);
    addOrderItem(&oi2);

    // Print products, orders, and order items
    printProducts();
    printOrders();
    printOrderItems();

    return 0;
}