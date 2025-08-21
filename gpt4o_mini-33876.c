//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    MenuItem orderedItems[MAX_ITEMS];
    int orders;
} Order;

Menu createMenu() {
    Menu menu;
    menu.count = 0;

    // Sample Menu Items
    strcpy(menu.items[0].name, "Espresso");
    menu.items[0].price = 2.50;
    strcpy(menu.items[1].name, "Cappuccino");
    menu.items[1].price = 3.00;
    strcpy(menu.items[2].name, "Latte");
    menu.items[2].price = 3.50;
    strcpy(menu.items[3].name, "Sandwich");
    menu.items[3].price = 4.00;
    strcpy(menu.items[4].name, "Cake");
    menu.items[4].price = 2.00;

    menu.count = 5;

    return menu;
}

void displayMenu(Menu menu) {
    printf("----- Cafe Menu -----\n");
    for (int i = 0; i < menu.count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu.items[i].name, menu.items[i].price);
    }
    printf("---------------------\n");
}

void takeOrder(Menu menu, Order *order) {
    int choice;
    order->orders = 0;
    printf("Please enter the item numbers you want to order (0 to finish):\n");
    
    while (1) {
        int valid = 0;
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        }
        
        if (choice > 0 && choice <= menu.count) {
            order->orderedItems[order->orders++] = menu.items[choice - 1];
            valid = 1;
            printf("Added %s to your order.\n", menu.items[choice - 1].name);
        }

        if (!valid) {
            printf("Invalid choice. Please select an item by its number.\n");
        }
    }
}

float calculateTotal(Order order) {
    float total = 0.0;
    for (int i = 0; i < order.orders; i++) {
        total += order.orderedItems[i].price;
    }
    return total;
}

void printReceipt(Order order, float total) {
    printf("\n----- Receipt -----\n");
    for (int i = 0; i < order.orders; i++) {
        printf("%s - $%.2f\n", order.orderedItems[i].name, order.orderedItems[i].price);
    }
    printf("-------------------\n");
    printf("Total: $%.2f\n", total);
    printf("-------------------\n");
}

void clearOrders(Order *order) {
    order->orders = 0;
}

int main() {
    Menu menu = createMenu();
    Order order;
    int choice;
    
    while (1) {
        printf("\nWelcome to the Cafe Billing System\n");
        printf("1. Display Menu\n");
        printf("2. Take Order\n");
        printf("3. Print Receipt\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayMenu(menu);
                break;
            case 2:
                takeOrder(menu, &order);
                break;
            case 3:
                if (order.orders == 0) {
                    printf("No order to print. Please take an order first.\n");
                } else {
                    float total = calculateTotal(order);
                    printReceipt(order, total);
                    clearOrders(&order);
                }
                break;
            case 4:
                printf("Thank you for visiting the cafe!\n");
                exit(0);
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    }

    return 0;
}