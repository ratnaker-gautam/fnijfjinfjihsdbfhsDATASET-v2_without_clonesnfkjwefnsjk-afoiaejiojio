//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_PRODUCTS 100
#define MAX_ORDERS 100
#define MAX_THREADS 10

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    int id;
    int productId;
    int quantity;
    float totalPrice;
    time_t orderTime;
} Order;

Product products[MAX_PRODUCTS];
Order orders[MAX_ORDERS];

int numProducts = 0;
int numOrders = 0;

void addProduct(Product* product) {
    products[numProducts] = *product;
    numProducts++;
}

void addOrder(Order* order) {
    orders[numOrders] = *order;
    numOrders++;
}

void* processOrder(void* arg) {
    Order* order = (Order*) arg;

    Product* product = NULL;
    for (int i = 0; i < numProducts; i++) {
        if (products[i].id == order->productId) {
            product = &products[i];
            break;
        }
    }

    if (product == NULL) {
        printf("Product not found for order %d\n", order->id);
        return NULL;
    }

    if (product->quantity < order->quantity) {
        printf("Insufficient stock for order %d\n", order->id);
        return NULL;
    }

    product->quantity -= order->quantity;

    order->totalPrice = order->quantity * product->price;

    printf("Order %d processed successfully\n", order->id);

    return NULL;
}

int main() {
    srand(time(NULL));

    Product product1 = {1, "Product 1", 100, 10.0};
    Product product2 = {2, "Product 2", 50, 20.0};

    addProduct(&product1);
    addProduct(&product2);

    Order order1 = {1, 1, 10, 0.0, time(NULL)};
    Order order2 = {2, 2, 20, 0.0, time(NULL)};

    addOrder(&order1);
    addOrder(&order2);

    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < numOrders; i++) {
        pthread_create(&threads[i], NULL, processOrder, &orders[i]);
    }

    for (int i = 0; i < numOrders; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}