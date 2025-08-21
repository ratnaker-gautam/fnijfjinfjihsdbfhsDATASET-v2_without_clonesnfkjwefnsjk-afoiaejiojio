//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_ORDERS 50

// Product structure
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Order structure
typedef struct {
    int orderID;
    Product product;
    int quantity;
} Order;

void addProduct(Product* products, int count, char name[50], int quantity, float price) {
    if (count >= MAX_PRODUCTS) {
        printf("Cannot add more products. Maximum limit reached.\n");
        return;
    }

    strcpy(products[count].name, name);
    products[count].quantity = quantity;
    products[count].price = price;

    printf("Product added successfully.\n");
}

void viewProducts(Product* products, int count) {
    printf("Viewing all products:\n");
    for (int i = 0; i < count; i++) {
        printf("Product ID: %d\n", i+1);
        printf("Name: %s\n", products[i].name);
        printf("Quantity: %d\n", products[i].quantity);
        printf("Price: $%.2f\n\n", products[i].price);
    }
}

void addOrder(Order* orders, int count, int orderID, Product product, int quantity) {
    if (count >= MAX_ORDERS) {
        printf("Cannot add more orders. Maximum limit reached.\n");
        return;
    }

    orders[count].orderID = orderID;
    orders[count].product = product;
    orders[count].quantity = quantity;

    printf("Order added successfully.\n");
}

void viewOrders(Order* orders, int count) {
    printf("Viewing all orders:\n");
    for (int i = 0; i < count; i++) {
        printf("Order ID: %d\n", orders[i].orderID);
        printf("Product Name: %s\n", orders[i].product.name);
        printf("Quantity: %d\n", orders[i].quantity);
        printf("Price: $%.2f\n\n", orders[i].product.price * orders[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int productCount = 0;
    Order orders[MAX_ORDERS];
    int orderCount = 0;

    while (1) {
        printf("Warehouse Management System\n");
        printf("1. Add product\n2. View products\n3. Add order\n4. View orders\n5. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[50];
                int quantity;
                float price;
                printf("Enter product name: ");
                scanf("%s", name);
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                printf("Enter price: ");
                scanf("%f", &price);
                addProduct(products, productCount, name, quantity, price);
                break;
            case 2:
                viewProducts(products, productCount);
                break;
            case 3:
                int orderID;
                printf("Enter order ID: ");
                scanf("%d", &orderID);
                int productIndex;
                printf("Enter product index: ");
                scanf("%d", &productIndex);
                Product product = products[productIndex - 1];
                int orderQuantity;
                printf("Enter order quantity: ");
                scanf("%d", &orderQuantity);
                addOrder(orders, orderCount, orderID, product, orderQuantity);
                break;
            case 4:
                viewOrders(orders, orderCount);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}