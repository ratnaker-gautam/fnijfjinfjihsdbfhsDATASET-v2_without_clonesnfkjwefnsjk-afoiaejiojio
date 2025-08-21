//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ORDERS 100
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
    char customerName[MAX_NAME_LENGTH];
    MenuItem orderedItems[MAX_ITEMS];
    int itemCount;
} Order;

Menu menu;
Order orders[MAX_ORDERS];
int orderCount = 0;

// Function to initialize the menu with items
void initializeMenu() {
    strcpy(menu.items[0].name, "Espresso");
    menu.items[0].price = 3.00;

    strcpy(menu.items[1].name, "Cappuccino");
    menu.items[1].price = 4.00;

    strcpy(menu.items[2].name, "Latte");
    menu.items[2].price = 4.50;

    strcpy(menu.items[3].name, "Tea");
    menu.items[3].price = 2.50;

    strcpy(menu.items[4].name, "Sandwich");
    menu.items[4].price = 5.00;

    menu.count = 5; // Total number of menu items
}

// Function to display the menu
void displayMenu() {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu.count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu.items[i].name, menu.items[i].price);
    }
}

// Function to take an order
void takeOrder() {
    Order newOrder;
    newOrder.itemCount = 0;

    printf("Enter customer name: ");
    scanf("%s", newOrder.customerName);
    
    int choice;
    do {
        displayMenu();
        printf("Select an item number to order (0 to finish): ");
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= menu.count) {
            newOrder.orderedItems[newOrder.itemCount++] = menu.items[choice - 1];
        } else if (choice != 0) {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0 && newOrder.itemCount < MAX_ITEMS);

    orders[orderCount++] = newOrder;
    printf("Order for %s has been placed successfully.\n", newOrder.customerName);
}

// Function to generate and display bill
void generateBill() {
    if (orderCount == 0) {
        printf("No orders to generate a bill.\n");
        return;
    }

    printf("\n--- Bill Summary ---\n");
    for (int i = 0; i < orderCount; i++) {
        Order currentOrder = orders[i];
        float total = 0.0;

        printf("Customer Name: %s\n", currentOrder.customerName);
        printf("Ordered Items:\n");

        for (int j = 0; j < currentOrder.itemCount; j++) {
            printf(" - %s - $%.2f\n", currentOrder.orderedItems[j].name, currentOrder.orderedItems[j].price);
            total += currentOrder.orderedItems[j].price;
        }

        printf("Total Amount: $%.2f\n", total);
        printf("--------------------------\n");
    }
}

// Main function
int main() {
    initializeMenu();
    int choice;

    do {
        printf("\n--- Cafe Billing System ---\n");
        printf("1. Display Menu\n");
        printf("2. Take Order\n");
        printf("3. Generate Bill\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayMenu();
                break;
            case 2:
                takeOrder();
                break;
            case 3:
                generateBill();
                break;
            case 4:
                printf("Exiting Cafe Billing System. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}