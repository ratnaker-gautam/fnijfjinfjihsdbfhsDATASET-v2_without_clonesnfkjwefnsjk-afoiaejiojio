//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char *name;
    int quantity;
    float price;
} product;

typedef struct {
    int id;
    char *name;
    char *address;
    char *phone;
} customer;

typedef struct {
    int id;
    char *name;
    int quantity;
    float price;
    int customer_id;
    int product_id;
} order;

product products[] = {
    {1, "Product 1", 10, 10.0},
    {2, "Product 2", 20, 15.0},
    {3, "Product 3", 30, 20.0},
};

customer customers[] = {
    {1, "Customer 1", "Address 1", "Phone 1"},
    {2, "Customer 2", "Address 2", "Phone 2"},
    {3, "Customer 3", "Address 3", "Phone 3"},
};

order orders[] = {
    {1, "Order 1", 10, 100.0, 1, 1},
    {2, "Order 2", 20, 200.0, 2, 2},
    {3, "Order 3", 30, 300.0, 3, 3},
};

int main() {
    int choice;

    do {
        printf("1. Add product\n");
        printf("2. Add customer\n");
        printf("3. Add order\n");
        printf("4. List products\n");
        printf("5. List customers\n");
        printf("6. List orders\n");
        printf("0. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                addCustomer();
                break;
            case 3:
                addOrder();
                break;
            case 4:
                listProducts();
                break;
            case 5:
                listCustomers();
                break;
            case 6:
                listOrders();
                break;
        }
    } while (choice != 0);

    return 0;
}

void addProduct() {
    int id;
    char *name;
    int quantity;
    float price;

    printf("Enter product id: ");
    scanf("%d", &id);

    printf("Enter product name: ");
    name = malloc(100);
    scanf("%s", name);

    printf("Enter product quantity: ");
    scanf("%d", &quantity);

    printf("Enter product price: ");
    scanf("%f", &price);

    product newProduct = {id, name, quantity, price};
    products[sizeof(products) / sizeof(product)] = newProduct;
}

void addCustomer() {
    int id;
    char *name;
    char *address;
    char *phone;

    printf("Enter customer id: ");
    scanf("%d", &id);

    printf("Enter customer name: ");
    name = malloc(100);
    scanf("%s", name);

    printf("Enter customer address: ");
    address = malloc(100);
    scanf("%s", address);

    printf("Enter customer phone: ");
    phone = malloc(100);
    scanf("%s", phone);

    customer newCustomer = {id, name, address, phone};
    customers[sizeof(customers) / sizeof(customer)] = newCustomer;
}

void addOrder() {
    int id;
    char *name;
    int quantity;
    float price;
    int customer_id;
    int product_id;

    printf("Enter order id: ");
    scanf("%d", &id);

    printf("Enter order name: ");
    name = malloc(100);
    scanf("%s", name);

    printf("Enter order quantity: ");
    scanf("%d", &quantity);

    printf("Enter order price: ");
    scanf("%f", &price);

    printf("Enter customer id: ");
    scanf("%d", &customer_id);

    printf("Enter product id: ");
    scanf("%d", &product_id);

    order newOrder = {id, name, quantity, price, customer_id, product_id};
    orders[sizeof(orders) / sizeof(order)] = newOrder;
}

void listProducts() {
    for (int i = 0; i < sizeof(products) / sizeof(product); i++) {
        printf("Product %d: %s, %d, %f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
}

void listCustomers() {
    for (int i = 0; i < sizeof(customers) / sizeof(customer); i++) {
        printf("Customer %d: %s, %s, %s\n", customers[i].id, customers[i].name, customers[i].address, customers[i].phone);
    }
}

void listOrders() {
    for (int i = 0; i < sizeof(orders) / sizeof(order); i++) {
        printf("Order %d: %s, %d, %f, %d, %d\n", orders[i].id, orders[i].name, orders[i].quantity, orders[i].price, orders[i].customer_id, orders[i].product_id);
    }
}