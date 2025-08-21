//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[100];
    int num_items;
} Order;

Order order;

void add_item(char *name, int quantity, float price) {
    strcpy(order.items[order.num_items].name, name);
    order.items[order.num_items].quantity = quantity;
    order.items[order.num_items].price = price;
    order.num_items++;
}

void print_order() {
    printf("Order:\n");
    for (int i = 0; i < order.num_items; i++) {
        printf("%s x %d = %.2f\n", order.items[i].name, order.items[i].quantity, order.items[i].price * order.items[i].quantity);
    }
}

float get_total() {
    float total = 0;
    for (int i = 0; i < order.num_items; i++) {
        total += order.items[i].price * order.items[i].quantity;
    }
    return total;
}

int main() {
    add_item("Coffee", 2, 2.50);
    add_item("Tea", 1, 1.50);
    add_item("Cake", 1, 3.00);

    print_order();

    printf("Total: %.2f\n", get_total());

    return 0;
}