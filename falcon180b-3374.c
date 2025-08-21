//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: random
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

struct Item {
    char name[50];
    double price;
};

struct Order {
    int numItems;
    struct Item items[MAX_ITEMS];
};

void addItem(struct Order* order) {
    if (order->numItems >= MAX_ITEMS) {
        printf("Sorry, you can only order up to %d items!\n", MAX_ITEMS);
        return;
    }

    printf("Enter the name of the item: ");
    scanf("%s", order->items[order->numItems].name);

    printf("Enter the price of the item: ");
    scanf("%lf", &order->items[order->numItems].price);

    order->numItems++;
}

void printOrder(struct Order order) {
    printf("Order:\n");
    for (int i = 0; i < order.numItems; i++) {
        printf("%s - $%.2lf\n", order.items[i].name, order.items[i].price);
    }
}

int main() {
    struct Order order;
    order.numItems = 0;

    while (1) {
        printf("Welcome to the Cafe Billing System!\n");
        printf("Please select an option:\n");
        printf("1. Add item to order\n");
        printf("2. View order\n");
        printf("3. Checkout\n");
        printf("4. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            addItem(&order);
            break;
        case 2:
            printOrder(order);
            break;
        case 3:
            double total = 0.0;
            for (int i = 0; i < order.numItems; i++) {
                total += order.items[i].price;
            }
            printf("Total: $%.2lf\n", total);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid option.\n");
        }
    }

    return 0;
}