//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define ITEM_NAME_LEN 100

typedef struct {
    char name[ITEM_NAME_LEN];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Order;

void initializeMenu(MenuItem menu[], int *menuSize) {
    strcpy(menu[0].name, "Coffee");
    menu[0].price = 2.50;
    strcpy(menu[1].name, "Tea");
    menu[1].price = 2.00;
    strcpy(menu[2].name, "Sandwich");
    menu[2].price = 4.50;
    strcpy(menu[3].name, "Cake");
    menu[3].price = 3.00;
    strcpy(menu[4].name, "Juice");
    menu[4].price = 2.75;
    *menuSize = 5;
}

void displayMenu(MenuItem menu[], int menuSize) {
    printf("========= Cafe Menu =========\n");
    for (int i = 0; i < menuSize; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("=============================\n");
}

void addToOrder(Order *order, MenuItem menu[], int menuSize) {
    int choice;
    printf("Enter the item number (0 to finish): ");
    while (scanf("%d", &choice) && choice != 0) {
        if (choice < 1 || choice > menuSize) {
            printf("Invalid item number. Please try again.\n");
        } else {
            printf("Enter quantity for %s: ", menu[choice - 1].name);
            int qty;
            scanf("%d", &qty);
            if (qty < 1) {
                printf("Quantity should be at least 1.\n");
            } else {
                order->items[order->itemCount++] = (MenuItem) {
                    .name = "", 
                    .price = menu[choice - 1].price,
                    .quantity = qty};
                strcpy(order->items[order->itemCount - 1].name, menu[choice - 1].name);
                printf("Added %d x %s to the order.\n", qty, menu[choice - 1].name);
            }
        }
        printf("Enter the item number (0 to finish): ");
    }
}

float calculateTotal(Order order) {
    float total = 0.0;
    for (int i = 0; i < order.itemCount; i++) {
        total += order.items[i].price * order.items[i].quantity;
    }
    return total;
}

void printBill(Order order) {
    printf("\n========= Your Bill =========\n");
    for (int i = 0; i < order.itemCount; i++) {
        printf("%d x %s - $%.2f\n", order.items[i].quantity, order.items[i].name, order.items[i].price);
    }
    printf("=============================\n");
    printf("Total: $%.2f\n", calculateTotal(order));
    printf("=============================\n");
}

int main() {
    MenuItem menu[MAX_ITEMS];
    int menuSize;
    Order order = {{0}, 0};

    initializeMenu(menu, &menuSize);
    
    displayMenu(menu, menuSize);
    
    addToOrder(&order, menu, menuSize);

    if (order.itemCount > 0) {
        printBill(order);
    } else {
        printf("No items selected. Exiting...\n");
    }

    return 0;
}