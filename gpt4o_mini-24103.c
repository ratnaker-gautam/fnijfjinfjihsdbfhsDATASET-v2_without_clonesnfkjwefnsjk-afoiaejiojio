//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define ITEM_NAME_LENGTH 30

struct MenuItem {
    char name[ITEM_NAME_LENGTH];
    float price;
};

struct OrderItem {
    struct MenuItem item;
    int quantity;
};

struct Order {
    struct OrderItem items[MAX_ITEMS];
    int itemCount;
};

void printMenu(struct MenuItem menu[], int itemCount) {
    printf("\n====================== Cafe Menu ======================\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("========================================================\n");
}

void addOrderItem(struct Order *order, struct MenuItem menu[], int itemCount) {
    int choice, quantity;
    
    printf("Enter the item number to order (0 to stop): ");
    scanf("%d", &choice);

    while (choice != 0) {
        if (choice < 1 || choice > itemCount) {
            printf("Invalid choice! Please select a valid item number.\n");
        } else {
            printf("Enter quantity for %s: ", menu[choice - 1].name);
            scanf("%d", &quantity);
            order->items[order->itemCount].item = menu[choice - 1];
            order->items[order->itemCount].quantity = quantity;
            order->itemCount++;
        }
        printf("Enter the item number to order (0 to stop): ");
        scanf("%d", &choice);
    }
}

float calculateTotal(struct Order *order) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->items[i].item.price * order->items[i].quantity;
    }
    return total;
}

void printReceipt(struct Order *order) {
    printf("\n====================== Receipt ======================\n");
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s x %d - $%.2f\n", order->items[i].item.name, order->items[i].quantity,
               order->items[i].item.price * order->items[i].quantity);
    }
    float total = calculateTotal(order);
    printf("------------------------------------------------------\n");
    printf("Total Bill: $%.2f\n", total);
    printf("========================================================\n");
}

int main() {
    struct MenuItem menu[] = {
        {"Coffee", 2.50},
        {"Tea", 1.50},
        {"Sandwich", 4.00},
        {"Cake", 3.00},
        {"Juice", 2.00},
        {"Ice Cream", 3.50},
        {"Burger", 5.00}
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);
    
    struct Order order;
    order.itemCount = 0;

    char continueOrder = 'y';

    while (continueOrder == 'y') {
        printMenu(menu, menuSize);
        addOrderItem(&order, menu, menuSize);
        
        printf("Would you like to finalize the order and print the receipt? (y/n): ");
        scanf(" %c", &continueOrder);
        
        if (continueOrder == 'y') {
            printReceipt(&order);
            order.itemCount = 0; // Reset order for new orders
        } else {
            printf("Order has not been finalized. You can continue adding items.\n");
        }

        printf("Would you like to place another order? (y/n): ");
        scanf(" %c", &continueOrder);
    }

    printf("Thank you for visiting our cafe!\n");
    return 0;
}