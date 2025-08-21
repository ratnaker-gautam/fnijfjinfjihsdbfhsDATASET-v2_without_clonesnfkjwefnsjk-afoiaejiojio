//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
} Menu;

typedef struct {
    Item orderedItems[MAX_ITEMS];
    int orderCount;
} Order;

void initializeMenu(Menu *menu) {
    strcpy(menu->items[0].name, "Coffee");
    menu->items[0].price = 2.50;
    strcpy(menu->items[1].name, "Tea");
    menu->items[1].price = 1.50;
    strcpy(menu->items[2].name, "Sandwich");
    menu->items[2].price = 3.00;
    strcpy(menu->items[3].name, "Cake");
    menu->items[3].price = 2.00;
    menu->itemCount = 4;
}

void printMenu(const Menu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("-------------------\n");
}

void takeOrder(Order *order, const Menu *menu) {
    int choice;
    while (1) {
        printf("Enter item number to order (0 to finish): ");
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > menu->itemCount) {
            printf("Invalid choice. Please try again.\n");
        } else {
            order->orderedItems[order->orderCount++] = menu->items[choice - 1];
            printf("Added %s to your order.\n", menu->items[choice - 1].name);
        }
    }
}

void printOrder(const Order *order) {
    float total = 0;
    printf("\n--- Your Order ---\n");
    for (int i = 0; i < order->orderCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, order->orderedItems[i].name, order->orderedItems[i].price);
        total += order->orderedItems[i].price;
    }
    printf("-------------------\n");
    printf("Total Amount: $%.2f\n", total);
}

void processPayment(float total) {
    float amountPaid;
    printf("Please enter the amount to pay: $");
    scanf("%f", &amountPaid);
    
    if (amountPaid < total) {
        printf("Insufficient amount! Please enter a valid payment.\n");
        processPayment(total);
    } else {
        printf("Thank you for your payment of $%.2f. Your change is $%.2f.\n", amountPaid, amountPaid - total);
    }
}

int main() {
    Menu menu;
    Order order;
    order.orderCount = 0;

    initializeMenu(&menu);
    
    char choice;
    while (1) {
        printf("\nWelcome to the Cafe!\n");
        printMenu(&menu);
        takeOrder(&order, &menu);
        
        if (order.orderCount > 0) {
            printOrder(&order);
            processPayment(order.orderedItems[0].price); // Process payment based on first ordered item (total will be calculated later)
        }

        printf("Would you like to order again? (Y/N): ");
        getchar(); // To clear the buffer
        choice = getchar();
        if (choice != 'Y' && choice != 'y') {
            break;
        }

        // Reset order for next round
        order.orderCount = 0;
    }
    
    printf("Thank you for visiting our cafe! Goodbye!\n");
    return 0;
}