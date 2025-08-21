//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 1000
#define MAX_STOCK 10000
#define MAX_ORDERS 1000

struct Item {
    char name[50];
    int id;
    int quantity;
    float price;
};

struct Order {
    int order_id;
    int item_id;
    int quantity;
    float price;
};

void generateItems(struct Item items[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].id = i;
        sprintf(items[i].name, "Item %d", i);
        items[i].quantity = rand() % MAX_STOCK;
        items[i].price = (float) rand() / RAND_MAX * 100;
    }
}

void generateOrders(struct Order orders[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ORDERS; i++) {
        orders[i].order_id = i;
        orders[i].item_id = rand() % MAX_ITEMS;
        orders[i].quantity = rand() % MAX_STOCK;
        orders[i].price = (float) rand() / RAND_MAX * 100;
    }
}

void displayItems(struct Item items[]) {
    printf("Item ID | Item Name | Quantity | Price\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d | %s | %d | %.2f\n", items[i].id, items[i].name, items[i].quantity, items[i].price);
    }
}

void displayOrders(struct Order orders[]) {
    printf("Order ID | Item ID | Quantity | Price\n");
    for (int i = 0; i < MAX_ORDERS; i++) {
        printf("%d | %d | %d | %.2f\n", orders[i].order_id, orders[i].item_id, orders[i].quantity, orders[i].price);
    }
}

int main() {
    struct Item items[MAX_ITEMS];
    struct Order orders[MAX_ORDERS];

    generateItems(items);
    generateOrders(orders);

    displayItems(items);
    displayOrders(orders);

    return 0;
}