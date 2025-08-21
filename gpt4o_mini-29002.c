//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define ITEM_NAME_LENGTH 30
#define CUSTOMER_NAME_LENGTH 50

typedef struct {
    char name[ITEM_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    char customerName[CUSTOMER_NAME_LENGTH];
    MenuItem items[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int itemCount;
} Order;

MenuItem menu[] = {
    {"Coffee", 2.5},
    {"Tea", 1.5},
    {"Sandwich", 3.0},
    {"Biscuit", 0.5},
    {"Juice", 2.0},
    {"Cake", 4.0}
};

int menuSize = sizeof(menu) / sizeof(menu[0]);

void displayMenu() {
    printf("\n*** Cafe Menu ***\n");
    for (int i = 0; i < menuSize; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void takeOrder(Order* order) {
    char continueOrder;
    order->itemCount = 0;

    printf("Enter customer name: ");
    fgets(order->customerName, CUSTOMER_NAME_LENGTH, stdin);
    // Remove newline from string
    order->customerName[strcspn(order->customerName, "\n")] = 0;

    do {
        displayMenu();
        printf("Select item number: ");
        int itemNumber;
        scanf("%d", &itemNumber);
        if (itemNumber < 1 || itemNumber > menuSize) {
            printf("Invalid item selection. Please try again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu[itemNumber - 1].name);
        int quantity;
        scanf("%d", &quantity);
        if (quantity <= 0) {
            printf("Quantity must be greater than 0.\n");
            continue;
        }

        order->items[order->itemCount] = menu[itemNumber - 1];
        order->quantities[order->itemCount] = quantity;
        order->itemCount++;

        printf("Do you want to add more items? (y/n): ");
        scanf(" %c", &continueOrder);
    } while (continueOrder == 'y' && order->itemCount < MAX_ITEMS);

    printf("Your order has been taken!\n");
}

float calculateTotal(Order* order) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->items[i].price * order->quantities[i];
    }
    return total;
}

void printReceipt(Order* order, float total) {
    printf("\n*** Receipt ***\n");
    printf("Customer Name: %s\n", order->customerName);
    printf("Items Ordered:\n");
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s (x%d) - $%.2f\n", order->items[i].name, order->quantities[i], 
                                         order->items[i].price * order->quantities[i]);
    }
    printf("------------------------\n");
    printf("Total Amount: $%.2f\n", total);
    printf("Thank you for visiting the cafe!\n");
}

int main() {
    Order order;
    char moreOrders;

    do {
        takeOrder(&order);
        float total = calculateTotal(&order);
        printReceipt(&order, total);

        printf("Do you want to take another order? (y/n): ");
        scanf(" %c", &moreOrders);
        while (getchar() != '\n');  // Clear input buffer

    } while (moreOrders == 'y');

    printf("Exiting the billing system. Have a great day!\n");
    return 0;
}