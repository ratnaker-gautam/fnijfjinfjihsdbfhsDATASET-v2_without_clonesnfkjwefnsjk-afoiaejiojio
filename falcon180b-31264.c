//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU_ITEMS 100
#define MAX_ORDERS 100

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    int quantity;
    MenuItem item;
} Order;

MenuItem menu[MAX_MENU_ITEMS];
Order order[MAX_ORDERS];
int numMenuItems = 0;
int numOrders = 0;

void addMenuItem(char* name, float price) {
    if (numMenuItems >= MAX_MENU_ITEMS) {
        printf("Error: Too many menu items.\n");
        return;
    }
    strcpy(menu[numMenuItems].name, name);
    menu[numMenuItems].price = price;
    numMenuItems++;
}

void addOrder(int quantity, char* itemName) {
    if (numOrders >= MAX_ORDERS) {
        printf("Error: Too many orders.\n");
        return;
    }
    for (int i = 0; i < numMenuItems; i++) {
        if (strcmp(menu[i].name, itemName) == 0) {
            order[numOrders].item = menu[i];
            order[numOrders].quantity = quantity;
            numOrders++;
            return;
        }
    }
    printf("Error: Invalid menu item.\n");
}

void displayMenu() {
    printf("Menu:\n");
    for (int i = 0; i < numMenuItems; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu[i].name, menu[i].price);
    }
}

void displayOrder() {
    printf("Order:\n");
    for (int i = 0; i < numOrders; i++) {
        printf("%d. %s - $%.2f - %d\n", i+1, order[i].item.name, order[i].item.price, order[i].quantity);
    }
}

void calculateTotal() {
    float total = 0;
    for (int i = 0; i < numOrders; i++) {
        total += order[i].item.price * order[i].quantity;
    }
    printf("Total: $%.2f\n", total);
}

int main() {
    addMenuItem("Coffee", 3.50);
    addMenuItem("Tea", 2.50);
    addMenuItem("Cake", 5.00);
    addMenuItem("Cookies", 2.00);

    addOrder(2, "Coffee");
    addOrder(1, "Tea");
    addOrder(1, "Cake");

    displayMenu();
    displayOrder();
    calculateTotal();

    return 0;
}