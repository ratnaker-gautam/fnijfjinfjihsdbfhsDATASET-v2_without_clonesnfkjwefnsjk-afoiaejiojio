//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 20
#define ITEM_NAME_LEN 30

typedef struct {
    char itemName[ITEM_NAME_LEN];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Order;

void displayMenu(MenuItem menu[], int size) {
    printf("\n--- Cafe Menu ---\n");
    for(int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].itemName, menu[i].price);
    }
    printf("-------------------\n");
}

void takeOrder(MenuItem menu[], int size, Order *order) {
    int itemChoice, quantity;

    order->itemCount = 0;

    while (1) {
        printf("\nEnter the item number you want to order (0 to finish): ");
        scanf("%d", &itemChoice);
        
        if (itemChoice == 0) {
            break;
        }

        if (itemChoice < 1 || itemChoice > size) {
            printf("Invalid choice. Please choose again.\n");
            continue;
        }

        printf("Enter the quantity for %s: ", menu[itemChoice - 1].itemName);
        scanf("%d", &quantity);

        order->items[order->itemCount].price = menu[itemChoice - 1].price;
        strcpy(order->items[order->itemCount].itemName, menu[itemChoice - 1].itemName);
        order->items[order->itemCount].quantity = quantity;

        order->itemCount++;
        printf("Added %d x %s to your order.\n", quantity, menu[itemChoice - 1].itemName);
    }
}

float calculateTotal(Order *order) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->items[i].price * order->items[i].quantity;
    }
    return total;
}

void generateReceipt(Order *order) {
    printf("\n--- Receipt ---\n");
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s x %d = $%.2f\n", order->items[i].itemName, order->items[i].quantity,
               order->items[i].price * order->items[i].quantity);
    }
    printf("-------------------\n");
    printf("Total Amount: $%.2f\n", calculateTotal(order));
    printf("-------------------\n");
}

int main() {
    MenuItem menu[] = {
        {"Coffee", 2.5},
        {"Tea", 2.0},
        {"Sandwich", 3.5},
        {"Burger", 4.0},
        {"Cake", 2.75},
        {"Ice Cream", 3.0}
    };

    Order order;
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    while (1) {
        char continueOrder;
        printf("\nWelcome to the Cafe Billing System!\n");
        displayMenu(menu, menuSize);

        takeOrder(menu, menuSize, &order);
        generateReceipt(&order);

        printf("Would you like to place another order? (y/n): ");
        scanf(" %c", &continueOrder);
        if (continueOrder != 'y' && continueOrder != 'Y') {
            break;
        }
    }

    printf("Thank you for visiting our cafe!\n");
    return 0;
}