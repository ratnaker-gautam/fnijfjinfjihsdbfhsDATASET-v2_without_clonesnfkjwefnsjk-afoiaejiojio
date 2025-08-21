//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_CATEGORIES 100
#define MAX_CUSTOMERS 1000
#define MAX_ORDERS 100
#define MAX_ORDER_DETAILS 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
    int category_id;
} Product;

typedef struct {
    int id;
    char name[50];
} Category;

typedef struct {
    int id;
    char name[50];
    int order_id;
    int customer_id;
} Order;

typedef struct {
    int id;
    char name[50];
    int order_id;
    int product_id;
    int quantity;
    float price;
} OrderDetail;

Product products[MAX_PRODUCTS];
Category categories[MAX_CATEGORIES];
Order orders[MAX_ORDERS];
OrderDetail order_details[MAX_ORDER_DETAILS];

int num_products = 0;
int num_categories = 0;
int num_orders = 0;
int num_order_details = 0;

void add_product(Product* product) {
    products[num_products] = *product;
    num_products++;
}

void add_category(Category* category) {
    categories[num_categories] = *category;
    num_categories++;
}

void add_order(Order* order) {
    orders[num_orders] = *order;
    num_orders++;
}

void add_order_detail(OrderDetail* order_detail) {
    order_details[num_order_details] = *order_detail;
    num_order_details++;
}

int main() {
    // Initialize sample data
    Product sample_product = { 1, "Sample Product", 100, 10.00, 1 };
    Category sample_category = { 1, "Sample Category" };
    Order sample_order = { 1, "Sample Order", 1, 1 };
    OrderDetail sample_order_detail = { 1, "Sample Order Detail", 1, 1, 10, 10.00 };

    // Add sample data
    add_product(&sample_product);
    add_category(&sample_category);
    add_order(&sample_order);
    add_order_detail(&sample_order_detail);

    // Print sample data
    printf("Product ID: %d, Name: %s, Quantity: %d, Price: $%.2f, Category ID: %d\n", sample_product.id, sample_product.name, sample_product.quantity, sample_product.price, sample_product.category_id);
    printf("Category ID: %d, Name: %s\n", sample_category.id, sample_category.name);
    printf("Order ID: %d, Name: %s, Customer ID: %d\n", sample_order.id, sample_order.name, sample_order.customer_id);
    printf("Order Detail ID: %d, Order ID: %d, Product ID: %d, Quantity: %d, Price: $%.2f\n", sample_order_detail.id, sample_order_detail.order_id, sample_order_detail.product_id, sample_order_detail.quantity, sample_order_detail.price);

    return 0;
}