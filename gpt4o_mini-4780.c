//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: puzzling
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

void initializeMenu(CafeMenu *menu) {
    menu->itemCount = 0;
    strcpy(menu->items[menu->itemCount].name, "Espresso");
    menu->items[menu->itemCount].price = 2.5;
    menu->items[menu->itemCount++].quantity = 0;
    
    strcpy(menu->items[menu->itemCount].name, "Cappuccino");
    menu->items[menu->itemCount].price = 3.0;
    menu->items[menu->itemCount++].quantity = 0;

    strcpy(menu->items[menu->itemCount].name, "Latte");
    menu->items[menu->itemCount].price = 3.5;
    menu->items[menu->itemCount++].quantity = 0;

    strcpy(menu->items[menu->itemCount].name, "Mocha");
    menu->items[menu->itemCount].price = 4.0;
    menu->items[menu->itemCount++].quantity = 0;

    strcpy(menu->items[menu->itemCount].name, "Tea");
    menu->items[menu->itemCount].price = 2.0;
    menu->items[menu->itemCount++].quantity = 0;

    printf("Cafe Menu Initialized.\n");
}

void displayMenu(CafeMenu *menu) {
    printf("\n--- Welcome to Our Cafe ---\n");
    printf("No. | Item            | Price   | Ordered\n");
    printf("-------------------------------------------\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%-3d | %-15s | $%.2f  | %d\n", i+1, menu->items[i].name, menu->items[i].price, menu->items[i].quantity);
    }
    printf("-------------------------------------------\n");
}

void takeOrder(CafeMenu *menu) {
    int choice, qty;

    while (1) {
        displayMenu(menu);
        printf("Select the item number to order (0 to finish): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        }
        
        if (choice < 1 || choice > menu->itemCount) {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu->items[choice - 1].name);
        scanf("%d", &qty);
        
        if (qty < 0) {
            printf("Quantity cannot be negative.\n");
        } else {
            menu->items[choice - 1].quantity += qty;
            printf("Added %d x %s to your order.\n", qty, menu->items[choice - 1].name);
        }
    }
}

void generateBill(CafeMenu *menu) {
    float total = 0;
    
    printf("\n--- Your Order Summary ---\n");
    printf("Item            | Quantity | Subtotal\n");
    printf("------------------------------------------\n");
    
    for (int i = 0; i < menu->itemCount; i++) {
        if (menu->items[i].quantity > 0) {
            float subtotal = menu->items[i].quantity * menu->items[i].price;
            printf("%-15s | %-8d | $%.2f\n", menu->items[i].name, menu->items[i].quantity, subtotal);
            total += subtotal;
        }
    }
    
    printf("------------------------------------------\n");
    printf("Total Amount: $%.2f\n", total);
    printf("Thank you for visiting our cafe!\n");
}

int main() {
    CafeMenu cafeMenu;
    initializeMenu(&cafeMenu);
    
    takeOrder(&cafeMenu);
    
    generateBill(&cafeMenu);
    
    return 0;
}