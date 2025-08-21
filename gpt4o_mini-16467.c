//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ORDERS 100
#define MAX_NAME_LENGTH 50
#define MAX_ITEM_LENGTH 50

struct MenuItem {
    char name[MAX_ITEM_LENGTH];
    float price;
};

struct Order {
    char customerName[MAX_NAME_LENGTH];
    struct MenuItem items[MAX_ORDERS];
    int itemCount;
};

struct MenuItem menu[] = {
    {"Tea", 1.5},
    {"Coffee", 2.0},
    {"Scone", 1.0},
    {"Sandwich", 3.5},
    {"Cake", 2.5},
};

int menuSize = sizeof(menu) / sizeof(menu[0]);

void displayMenu() {
    printf("\n----- Menu -----\n");
    for (int i = 0; i < menuSize; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("-----------------\n");
}

void addOrder(struct Order *order) {
    int choice;
    while (1) {
        displayMenu();
        
        printf("Choose an item to order (or press 0 to finish): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= menuSize) {
            order->items[order->itemCount++] = menu[choice - 1];
            printf("Added %s to the order.\n", menu[choice - 1].name);
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }
}

float calculateTotal(struct Order *order) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->items[i].price;
    }
    return total;
}

void printBill(struct Order *order) {
    printf("\n----- Bill for %s -----\n", order->customerName);
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
    float total = calculateTotal(order);
    printf("----------------------\n");
    printf("Total: $%.2f\n", total);
    printf("Thank you for visiting the Cafe at 221B Baker Street!\n");
}

int main() {
    struct Order order;
    order.itemCount = 0;

    printf("Welcome to the Cafe at 221B Baker Street!\n");
    printf("Please provide your name: ");
    fgets(order.customerName, sizeof(order.customerName), stdin);
    order.customerName[strcspn(order.customerName, "\n")] = 0; // Remove newline character

    addOrder(&order);
    
    if (order.itemCount > 0) {
        printBill(&order);
    } else {
        printf("No items ordered. Have a splendid day!\n");
    }

    return 0;
}