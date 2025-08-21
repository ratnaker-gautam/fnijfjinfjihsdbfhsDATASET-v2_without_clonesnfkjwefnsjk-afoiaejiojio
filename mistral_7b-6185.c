//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MENU_ITEMS 100
#define MAX_ORDER_ITEMS 10
#define MAX_NAME_LENGTH 20
#define MAX_ORDER_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    int qty;
    MenuItem item;
} OrderItem;

typedef struct {
    MenuItem menu[MAX_MENU_ITEMS];
    OrderItem orders[MAX_ORDER_ITEMS];
    int menuCount, orderCount;
} Cafe;

Cafe cafe;

void initCafe() {
    cafe.menuCount = 0;
    cafe.orderCount = 0;
}

void addMenuItem(const char *name, float price) {
    if (cafe.menuCount < MAX_MENU_ITEMS) {
        strcpy(cafe.menu[cafe.menuCount].name, name);
        cafe.menu[cafe.menuCount].price = price;
        cafe.menuCount++;
    } else {
        printf("Error: Max menu items reached.\n");
    }
}

void addOrderItem(const char *name, int qty) {
    if (cafe.orderCount < MAX_ORDER_ITEMS) {
        for (int i = 0; i < cafe.menuCount; i++) {
            if (strcasecmp(cafe.menu[i].name, name) == 0) {
                cafe.orders[cafe.orderCount].item = cafe.menu[i];
                cafe.orders[cafe.orderCount].qty = qty;
                cafe.orderCount++;
                break;
            }
        }
    } else {
        printf("Error: Max order items reached.\n");
    }
}

void printMenu() {
    printf("\n*** MENU ***\n");
    for (int i = 0; i < cafe.menuCount; i++) {
        printf("%d. %s - %.2f\n", i+1, cafe.menu[i].name, cafe.menu[i].price);
    }
}

void printOrders() {
    printf("\n*** ORDERS ***\n");
    for (int i = 0; i < cafe.orderCount; i++) {
        printf("%s x %d = %.2f\n", cafe.orders[i].item.name, cafe.orders[i].qty, cafe.orders[i].item.price * cafe.orders[i].qty);
    }
}

void calculateTotal() {
    float total = 0;
    for (int i = 0; i < cafe.orderCount; i++) {
        total += cafe.orders[i].item.price * cafe.orders[i].qty;
    }
    printf("\nTotal: %.2f\n", total);
}

int main() {
    initCafe();

    addMenuItem("Espresso", 2.50);
    addMenuItem("Cappuccino", 3.25);
    addMenuItem("Latte", 3.75);
    addMenuItem("Americano", 2.75);

    addOrderItem("Espresso", 3);
    addOrderItem("Cappuccino", 1);
    addOrderItem("Latte", 2);

    printMenu();
    printOrders();
    calculateTotal();

    return 0;
}