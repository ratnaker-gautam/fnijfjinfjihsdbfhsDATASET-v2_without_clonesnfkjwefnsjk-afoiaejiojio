//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 20
#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    float price;
} Item;

typedef struct {
    int numItems;
    Item items[MAX_ITEMS];
} Order;

void printOrder(Order order) {
    printf("Order:\n");
    for (int i = 0; i < order.numItems; i++) {
        printf("%s: $%.2f\n", order.items[i].name, order.items[i].price);
    }
}

void addItem(Order* order, char* name, float price) {
    if (order->numItems >= MAX_ITEMS) {
        printf("Error: Order is full.\n");
        return;
    }
    strcpy(order->items[order->numItems].name, name);
    order->items[order->numItems].price = price;
    order->numItems++;
}

void removeItem(Order* order, int index) {
    if (index >= order->numItems || index < 0) {
        printf("Error: Invalid index.\n");
        return;
    }
    order->numItems--;
    for (int i = index; i < order->numItems; i++) {
        strcpy(order->items[i].name, order->items[i+1].name);
        order->items[i].price = order->items[i+1].price;
    }
}

int main() {
    Order order;
    order.numItems = 0;

    addItem(&order, "Coffee", 3.50);
    addItem(&order, "Cake", 4.50);
    addItem(&order, "Tea", 2.50);

    printf("Order:\n");
    printOrder(order);

    removeItem(&order, 1);

    printf("\nAfter removing item 1:\n");
    printOrder(order);

    return 0;
}