//Falcon2-11B DATASET v1.0 Category: Cafe Billing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

// Structure to hold menu items
struct MenuItem {
    char name[50];
    double price;
};

// Structure to hold order
struct Order {
    int numItems;
    double totalPrice;
    struct MenuItem* menuItems;
};

// Function to print menu
void printMenu(struct MenuItem* menu) {
    int i;
    printf("Menu:\n");
    for (i = 0; i < 5; i++) {
        printf("%s - $%.2f\n", menu[i].name, menu[i].price);
    }
}

// Function to process order
void processOrder(struct MenuItem* menu, struct Order* order) {
    int i;
    for (i = 0; i < 5; i++) {
        if (menu[i].name == "Burger") {
            order->numItems++;
            order->totalPrice += menu[i].price;
            order->menuItems[i] = menu[i];
        }
    }
}

// Function to print receipt
void printReceipt(struct Order* order) {
    printf("Receipt:\n");
    printf("Num items: %d\n", order->numItems);
    printf("Total price: $%.2f\n", order->totalPrice);
    for (int i = 0; i < order->numItems; i++) {
        printf("Item: %s - $%.2f\n", order->menuItems[i].name, order->menuItems[i].price);
    }
}

int main() {
    // Define menu items
    struct MenuItem menu[] = {
        {"Burger", 5.99},
        {"Fries", 2.99},
        {"Coke", 1.50},
        {"Salad", 4.99},
        {"Pizza", 6.99}
    };

    // Define order
    struct Order order;
    order.numItems = 0;
    order.totalPrice = 0.0;
    order.menuItems = NULL;

    // Print menu
    printMenu(menu);

    // Process order
    processOrder(menu, &order);

    // Print receipt
    printf("\n");
    printReceipt(&order);

    return 0;
}