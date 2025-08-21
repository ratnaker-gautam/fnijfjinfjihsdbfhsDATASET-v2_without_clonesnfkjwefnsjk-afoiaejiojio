//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Menu;

void initMenu(Menu *menu) {
    menu->itemCount = 0;
}

void addItem(Menu *menu, const char *name, float price) {
    if (menu->itemCount < MAX_ITEMS) {
        strncpy(menu->items[menu->itemCount].name, name, MAX_NAME_LENGTH);
        menu->items[menu->itemCount].price = price;
        menu->items[menu->itemCount].quantity = 0;
        menu->itemCount++;
    }
}

void displayMenu(const Menu *menu) {
    printf("\n=== Cafe Menu ===\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("===================\n");
}

void takeOrder(Menu *menu) {
    int itemIndex, quantity;
    char choice;

    do {
        displayMenu(menu);
        printf("Enter item number to order (0 to finish): ");
        scanf("%d", &itemIndex);
        
        if (itemIndex == 0) {
            break;
        }

        if (itemIndex < 1 || itemIndex > menu->itemCount) {
            printf("Invalid item number. Please try again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu->items[itemIndex - 1].name);
        scanf("%d", &quantity);

        if (quantity < 1) {
            printf("Quantity must be at least 1.\n");
        } else {
            menu->items[itemIndex - 1].quantity += quantity;
        }

        printf("Do you want to order another item? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');
}

void printBill(const Menu *menu) {
    float total = 0.0;
    printf("\n=== Bill ===\n");
    for (int i = 0; i < menu->itemCount; i++) {
        if (menu->items[i].quantity > 0) {
            float itemTotal = menu->items[i].price * menu->items[i].quantity;
            printf("%s x %d = $%.2f\n", menu->items[i].name, menu->items[i].quantity, itemTotal);
            total += itemTotal;
        }
    }
    printf("===================\nTotal: $%.2f\n", total);
}

void freeMenu(Menu *menu) {
    // No dynamic memory allocated in this example, but a placeholder for future needs.
}

int main() {
    Menu cafeMenu;
    initMenu(&cafeMenu);

    // Adding items to the cafe menu
    addItem(&cafeMenu, "Espresso", 2.50);
    addItem(&cafeMenu, "Latte", 3.75);
    addItem(&cafeMenu, "Cappuccino", 3.50);
    addItem(&cafeMenu, "Americano", 2.00);
    addItem(&cafeMenu, "Tea", 1.50);
    addItem(&cafeMenu, "Sandwich", 4.00);
    addItem(&cafeMenu, "Cake", 2.75);
    
    // Taking orders
    takeOrder(&cafeMenu);

    // Printing the bill
    printBill(&cafeMenu);

    // Freeing resources (if needed) 
    freeMenu(&cafeMenu);
    
    return 0;
}