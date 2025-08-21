//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_ORDERS 1000
#define MAX_LINE_ITEMS 10
#define MAX_LINE_ITEM_NAME_LEN 50
#define MAX_LINE_ITEM_QUANTITY 1000

typedef struct {
    char name[MAX_LINE_ITEM_NAME_LEN];
    int quantity;
} LineItem;

typedef struct {
    int orderId;
    int numLineItems;
    LineItem lineItems[MAX_LINE_ITEMS];
} Order;

typedef struct {
    char name[MAX_LINE_ITEM_NAME_LEN];
    int quantity;
    int price;
} Product;

int numProducts = 0;
Product products[MAX_PRODUCTS];

int numOrders = 0;
Order orders[MAX_ORDERS];

void addProduct(char* name, int quantity, int price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Too many products\n");
        return;
    }

    strncpy(products[numProducts].name, name, MAX_LINE_ITEM_NAME_LEN);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;

    numProducts++;
}

void addOrder(int orderId, int numLineItems, LineItem lineItems[]) {
    if (numOrders >= MAX_ORDERS) {
        printf("Error: Too many orders\n");
        return;
    }

    orders[numOrders].orderId = orderId;
    orders[numOrders].numLineItems = numLineItems;

    for (int i = 0; i < numLineItems; i++) {
        strncpy(orders[numOrders].lineItems[i].name, lineItems[i].name, MAX_LINE_ITEM_NAME_LEN);
        orders[numOrders].lineItems[i].quantity = lineItems[i].quantity;
    }

    numOrders++;
}

void printOrders() {
    for (int i = 0; i < numOrders; i++) {
        printf("Order %d:\n", orders[i].orderId);

        for (int j = 0; j < orders[i].numLineItems; j++) {
            printf(" - %s (%d)\n", orders[i].lineItems[j].name, orders[i].lineItems[j].quantity);
        }

        printf("\n");
    }
}

int main() {
    addProduct("Widget", 1000, 10);
    addProduct("Gizmo", 500, 20);

    addOrder(1, 2, (LineItem[]) { {"Widget", 100}, {"Gizmo", 50} });

    printOrders();

    return 0;
}