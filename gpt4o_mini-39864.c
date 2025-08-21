//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} CafeMenu;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    char date[11]; // Format: YYYY-MM-DD
    MenuItem order[MAX_ITEMS];
    int orderCount;
    float totalAmount;
} Order;

void initializeMenu(CafeMenu *menu) {
    menu->itemCount = 0;

    strcpy(menu->items[menu->itemCount++].name, "Scavenger Smoothie");
    menu->items[menu->itemCount - 1].price = 3.50;
    
    strcpy(menu->items[menu->itemCount++].name, "Raider Rations");
    menu->items[menu->itemCount - 1].price = 5.00;
    
    strcpy(menu->items[menu->itemCount++].name, "Marauder's Brew");
    menu->items[menu->itemCount - 1].price = 2.75;

    strcpy(menu->items[menu->itemCount++].name, "Nuclear Nachos");
    menu->items[menu->itemCount - 1].price = 4.25;
    
    printf("Menu Initialized: There are %d items available.\n", menu->itemCount);
}

void displayMenu(CafeMenu *menu) {
    printf("---- Post-Apocalyptic Cafe Menu ----\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("-------------------------------------\n");
}

void takeOrder(CafeMenu *menu, Order *order) {
    printf("Enter customer name: ");
    fgets(order->customerName, sizeof(order->customerName), stdin);
    order->customerName[strcspn(order->customerName, "\n")] = 0;  // Remove newline character
    
    printf("Enter order date (YYYY-MM-DD): ");
    fgets(order->date, sizeof(order->date), stdin);
    order->date[strcspn(order->date, "\n")] = 0;  // Remove newline character
    
    order->orderCount = 0;
    order->totalAmount = 0;

    int choice, quantity;
    while (1) {
        printf("Select item number to order (0 to finish): ");
        scanf("%d", &choice);
        if (choice == 0) break;
        
        if (choice < 1 || choice > menu->itemCount) {
            printf("Invalid choice! Try again.\n");
            continue;
        }
        
        printf("Enter quantity: ");
        scanf("%d", &quantity);

        if (quantity > 0) {
            order->order[order->orderCount] = menu->items[choice - 1];
            order->order[order->orderCount].quantity = quantity;
            order->totalAmount += order->order[order->orderCount].price * quantity;
            order->orderCount++;
            printf("Added %d x %s to the order. \n", quantity, menu->items[choice - 1].name);
        } else {
            printf("Invalid quantity! Should be more than 0.\n");
        }
    }
}

void printReceipt(Order *order) {
    printf("\n--- Order Receipt ---\n");
    printf("Customer: %s\n", order->customerName);
    printf("Date: %s\n", order->date);
    printf("---------------------\n");
    for (int i = 0; i < order->orderCount; i++) {
        printf("%d x %s - $%.2f\n", order->order[i].quantity, order->order[i].name, order->order[i].price);
    }
    printf("---------------------\n");
    printf("Total Amount: $%.2f\n", order->totalAmount);
    printf("---------------------\n");
}

int main() {
    CafeMenu menu;
    initializeMenu(&menu);
    
    while (1) {
        displayMenu(&menu);
        Order order;
        takeOrder(&menu, &order);
        printReceipt(&order);
        
        char anotherOrder[3];
        printf("Do you want to take another order? (yes/no): ");
        scanf("%s", anotherOrder);
        if (strcmp(anotherOrder, "no") == 0) {
            break;
        }
        while (getchar() != '\n'); // Clear input buffer
    }
    
    printf("Thanks for visiting the Post-Apocalyptic Cafe! Stay safe out there!\n");
    return 0;
}