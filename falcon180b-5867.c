//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 100
#define MAX_ORDERS 100
#define MAX_ORDER_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    char name[50];
    char address[100];
    int phone;
} Customer;

typedef struct {
    int customer_id;
    int order_id;
    Product product;
    int quantity;
} OrderItem;

typedef struct {
    int order_id;
    Customer customer;
    OrderItem items[MAX_ORDER_ITEMS];
    int num_items;
} Order;

Product products[MAX_PRODUCTS];
Customer customers[MAX_CUSTOMERS];
Order orders[MAX_ORDERS];

int num_products = 0;
int num_customers = 0;
int num_orders = 0;

void addProduct(Product product) {
    products[num_products++] = product;
}

void addCustomer(Customer customer) {
    customers[num_customers++] = customer;
}

void addOrder(Order order) {
    orders[num_orders++] = order;
}

int main() {
    // Add products
    addProduct((Product) {"Apple", 100, 0.5});
    addProduct((Product) {"Banana", 50, 0.3});

    // Add customers
    addCustomer((Customer) {"John", "123 Main St.", 5551234});

    // Place an order
    Order order = (Order) {0};
    order.customer = customers[0];
    order.items[0].product = products[0];
    order.items[0].quantity = 10;
    order.num_items = 1;
    addOrder(order);

    // Print all orders
    for (int i = 0; i < num_orders; i++) {
        printf("Order %d:\n", orders[i].order_id);
        printf("Customer: %s (%d)\n", orders[i].customer.name, orders[i].customer.phone);
        for (int j = 0; j < orders[i].num_items; j++) {
            printf("Item %d: %s - %d units - $%.2f\n", j+1, orders[i].items[j].product.name, orders[i].items[j].quantity, orders[i].items[j].product.price * orders[i].items[j].quantity);
        }
    }

    return 0;
}