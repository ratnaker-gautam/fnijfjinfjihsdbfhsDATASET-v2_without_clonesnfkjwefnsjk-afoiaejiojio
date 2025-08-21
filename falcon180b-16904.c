//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items allowed in a single order
#define MAX_ITEMS 10

typedef struct {
    char name[100];
    int price;
} Item;

typedef struct {
    int numItems;
    Item items[MAX_ITEMS];
} Order;

// Function to add an item to the order
void addItem(Order* order, char* name, int price) {
    if (order->numItems >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(order->items[order->numItems].name, name);
    order->items[order->numItems].price = price;
    order->numItems++;
}

// Function to calculate the total price of the order
int calculateTotal(Order* order) {
    int total = 0;

    for (int i = 0; i < order->numItems; i++) {
        total += order->items[i].price;
    }

    return total;
}

int main() {
    Order order;
    int choice;

    do {
        printf("Welcome to the Cafe Billing System!\n");
        printf("1. Add item\n2. Calculate total\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[100];
            int price;

            printf("Enter item name: ");
            scanf("%s", name);

            printf("Enter item price: ");
            scanf("%d", &price);

            addItem(&order, name, price);
            break;

        case 2:
            int total = calculateTotal(&order);

            printf("Total price: $%d\n", total);
            break;

        case 3:
            printf("Thank you for using our Cafe Billing System!\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }

    } while (choice!= 3);

    return 0;
}