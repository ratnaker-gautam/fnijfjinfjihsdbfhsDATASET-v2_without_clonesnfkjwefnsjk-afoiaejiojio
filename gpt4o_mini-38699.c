//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

// Structure to hold item details
typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

// Structure to hold order details
typedef struct {
    MenuItem items[MAX_ITEMS];
    int quantity[MAX_ITEMS];
    int itemCount;
} Order;

// Function prototypes
void displayMenu(MenuItem menu[], int menuSize);
void takeOrder(Order *order, MenuItem menu[], int menuSize);
float calculateTotal(Order order);
void printBill(Order order, float total);

int main() {
    // Define menu items
    MenuItem menu[] = {
        {"Coffee", 2.50},
        {"Tea", 1.50},
        {"Sandwich", 3.00},
        {"Cake", 2.00},
        {"Pasta", 5.00},
    };
    
    int menuSize = sizeof(menu) / sizeof(menu[0]);
    Order order;
    order.itemCount = 0;

    printf("Welcome to the C Cafe Billing System!\n");
    displayMenu(menu, menuSize);
    takeOrder(&order, menu, menuSize);

    float total = calculateTotal(order);
    printBill(order, total);

    return 0;
}

void displayMenu(MenuItem menu[], int menuSize) {
    printf("\n--- MENU ---\n");
    for (int i = 0; i < menuSize; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("Please enter the item number to order (0 to finish):\n");
}

void takeOrder(Order *order, MenuItem menu[], int menuSize) {
    int itemNumber, quantity;

    while (1) {
        scanf("%d", &itemNumber);
        if (itemNumber == 0) break;

        if (itemNumber < 1 || itemNumber > menuSize) {
            printf("Invalid item number. Please try again:\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu[itemNumber - 1].name);
        scanf("%d", &quantity);
        
        if (quantity <= 0) {
            printf("Invalid quantity. Please try again:\n");
            continue;
        }

        // Add item to order
        order->items[order->itemCount] = menu[itemNumber - 1];
        order->quantity[order->itemCount] = quantity;
        order->itemCount++;

        printf("Added %d x %s to your order.\n", quantity, menu[itemNumber - 1].name);
    }
}

float calculateTotal(Order order) {
    float total = 0.0;
    for (int i = 0; i < order.itemCount; i++) {
        total += order.items[i].price * order.quantity[i];
    }
    return total;
}

void printBill(Order order, float total) {
    printf("\n--- BILL ---\n");
    for (int i = 0; i < order.itemCount; i++) {
        printf("%s x %d - $%.2f\n", order.items[i].name, order.quantity[i], order.items[i].price * order.quantity[i]);
    }
    printf("\nTotal Amount Due: $%.2f\n", total);
    printf("Thank you for visiting C Cafe!\n");
}