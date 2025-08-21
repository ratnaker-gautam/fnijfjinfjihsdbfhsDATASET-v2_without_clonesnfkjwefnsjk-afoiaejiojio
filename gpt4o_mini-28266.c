//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

void initializeMenu(Menu *menu) {
    menu->count = 0;
}

void addItem(Menu *menu, const char *name, float price) {
    if (menu->count >= MAX_ITEMS) {
        printf("Menu is full. Cannot add more items.\n");
        return;
    }
    strcpy(menu->items[menu->count].name, name);
    menu->items[menu->count].price = price;
    menu->items[menu->count].quantity = 0;
    menu->count++;
}

void displayMenu(const Menu *menu) {
    printf("\nMenu:\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("\n");
}

void takeOrder(Menu *menu) {
    int choice, quantity;
    printf("Enter the item number to order (0 to finish): ");
    while (1) {
        scanf("%d", &choice);
        if (choice == 0) break;
        if (choice < 1 || choice > menu->count) {
            printf("Invalid choice. Please try again: ");
            continue;
        }
        printf("Enter quantity for %s: ", menu->items[choice - 1].name);
        scanf("%d", &quantity);
        menu->items[choice - 1].quantity += quantity;
    }
}

float calculateTotal(const Menu *menu) {
    float total = 0.0;
    for (int i = 0; i < menu->count; i++) {
        total += menu->items[i].price * menu->items[i].quantity;
    }
    return total;
}

void displayBill(const Menu *menu) {
    printf("\nBill:\n");
    for (int i = 0; i < menu->count; i++) {
        if (menu->items[i].quantity > 0) {
            printf("%s x %d - $%.2f\n", menu->items[i].name, menu->items[i].quantity, 
                   menu->items[i].price * menu->items[i].quantity);
        }
    }
    printf("Total: $%.2f\n", calculateTotal(menu));
}

void clearOrder(Menu *menu) {
    for (int i = 0; i < menu->count; i++) {
        menu->items[i].quantity = 0;
    }
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);

    // Adding menu items
    addItem(&cafeMenu, "Coffee", 2.50);
    addItem(&cafeMenu, "Tea", 2.00);
    addItem(&cafeMenu, "Sandwich", 5.00);
    addItem(&cafeMenu, "Salad", 3.50);
    addItem(&cafeMenu, "Cake", 4.00);

    while (1) {
        displayMenu(&cafeMenu);
        takeOrder(&cafeMenu);

        if (calculateTotal(&cafeMenu) > 0) {
            displayBill(&cafeMenu);
        } else {
            printf("No items ordered.\n");
        }

        printf("Do you want to make another order? (1 for Yes, 0 for No): ");
        int again;
        scanf("%d", &again);
        if (again != 1) break;

        clearOrder(&cafeMenu);
    }

    printf("Thank you for visiting! Goodbye!\n");
    return 0;
}