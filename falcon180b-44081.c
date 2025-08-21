//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct item {
    char name[50];
    float price;
};

struct order {
    int num_items;
    struct item items[MAX_ITEMS];
};

void add_item(struct order* order, char* name, float price) {
    if (order->num_items >= MAX_ITEMS) {
        printf("Error: Order is full.\n");
        return;
    }
    strcpy(order->items[order->num_items].name, name);
    order->items[order->num_items].price = price;
    order->num_items++;
}

float calculate_total(struct order order) {
    float total = 0.0;
    for (int i = 0; i < order.num_items; i++) {
        total += order.items[i].price;
    }
    return total;
}

void print_order(struct order order) {
    printf("Order:\n");
    for (int i = 0; i < order.num_items; i++) {
        printf("%s - $%.2f\n", order.items[i].name, order.items[i].price);
    }
    printf("Total: $%.2f\n", calculate_total(order));
}

int main() {
    struct order order = {0};
    add_item(&order, "Coffee", 2.50);
    add_item(&order, "Cake", 3.99);
    add_item(&order, "Sandwich", 4.99);
    print_order(order);
    return 0;
}