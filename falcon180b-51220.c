//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct item {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct order {
    char customer_name[50];
    int order_id;
    Item items[MAX_SIZE];
    int num_items;
} Order;

void add_item(Order* order, int index) {
    printf("Enter item name: ");
    scanf("%s", &(order->items[index].name));
    printf("Enter item quantity: ");
    scanf("%d", &(order->items[index].quantity));
    printf("Enter item price: ");
    scanf("%f", &(order->items[index].price));
    order->num_items++;
}

void remove_item(Order* order, int index) {
    order->num_items--;
    for (int i = index; i < order->num_items; i++) {
        strcpy(order->items[i].name, order->items[i+1].name);
        order->items[i].quantity = order->items[i+1].quantity;
        order->items[i].price = order->items[i+1].price;
    }
}

void display_items(Order* order) {
    printf("Order ID: %d\n", order->order_id);
    printf("Customer Name: %s\n", order->customer_name);
    printf("Items:\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("Name: %s\n", order->items[i].name);
        printf("Quantity: %d\n", order->items[i].quantity);
        printf("Price: $%.2f\n\n", order->items[i].price);
    }
}

int main() {
    Order order;
    strcpy(order.customer_name, "John Doe");
    order.order_id = 12345;
    order.num_items = 0;

    int choice;
    do {
        printf("\nWarehouse Management System\n");
        printf("1. Add item to order\n");
        printf("2. Remove item from order\n");
        printf("3. Display order\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_item(&order, order.num_items);
            break;
        case 2:
            if (order.num_items > 0) {
                remove_item(&order, order.num_items - 1);
            } else {
                printf("Order is empty.\n");
            }
            break;
        case 3:
            display_items(&order);
            break;
        case 4:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}