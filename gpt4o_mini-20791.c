//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int qty;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

void initializeMenu(Menu *menu) {
    menu->count = 0;
}

void addItem(Menu *menu, const char *name, float price) {
    if (menu->count < MAX_ITEMS) {
        strncpy(menu->items[menu->count].name, name, MAX_NAME_LENGTH - 1);
        menu->items[menu->count].name[MAX_NAME_LENGTH - 1] = '\0'; // ensure null termination
        menu->items[menu->count].price = price;
        menu->items[menu->count].qty = 0; // initialize quantity to 0
        menu->count++;
    } else {
        printf("Menu is full! Cannot add more items.\n");
    }
}

void printMenu(const Menu *menu) {
    printf("\n--- Menu ---\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("----------------\n");
}

float calculateTotal(const Menu *menu) {
    float total = 0.0;
    for (int i = 0; i < menu->count; i++) {
        if (menu->items[i].qty > 0) {
            total += menu->items[i].price * menu->items[i].qty;
        }
    }
    return total;
}

void takeOrder(Menu *menu) {
    int choice, qty;

    while (1) {
        printMenu(menu);
        printf("Select item number to order (or 0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break; // Finish ordering
        }
        
        if (choice < 1 || choice > menu->count) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu->items[choice - 1].name);
        scanf("%d", &qty);
        if (qty < 0) {
            printf("Quantity cannot be negative.\n");
        } else {
            menu->items[choice - 1].qty += qty;
        }
    }
}

void printBill(const Menu *menu) {
    printf("\n--- Bill ---\n");
    for (int i = 0; i < menu->count; i++) {
        if (menu->items[i].qty > 0) {
            printf("%s x %d = $%.2f\n", menu->items[i].name, menu->items[i].qty, menu->items[i].price * menu->items[i].qty);
        }
    }
    printf("----------------\n");
    printf("Total: $%.2f\n", calculateTotal(menu));
    printf("Thank you for dining with us!\n");
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);
    
    // Adding items to the menu:
    addItem(&cafeMenu, "Espresso", 2.50);
    addItem(&cafeMenu, "Cappuccino", 3.75);
    addItem(&cafeMenu, "Latte", 3.25);
    addItem(&cafeMenu, "Bagel", 1.50);
    addItem(&cafeMenu, "Sandwich", 4.00);
    
    printf("Welcome to the C Cafe Billing System!\n");
    takeOrder(&cafeMenu);
    printBill(&cafeMenu);
    
    return 0;
}