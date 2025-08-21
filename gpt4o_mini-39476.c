//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 50

typedef struct {
    char name[50];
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

void addItem(Menu *menu, char *name, float price) {
    if (menu->count < MAX_ITEMS) {
        MenuItem newItem;
        snprintf(newItem.name, sizeof(newItem.name), "%s", name);
        newItem.price = price;
        newItem.quantity = 0;
        menu->items[menu->count++] = newItem;
    } else {
        printf("Menu is full!\n");
    }
}

void displayMenu(const Menu *menu) {
    printf("\nMenu:\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void placeOrder(Menu *menu) {
    int choice, quantity;
    float total = 0.0f;

    while (1) {
        displayMenu(menu);
        printf("Select item number to order (0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0) break;

        if (choice > 0 && choice <= menu->count) {
            printf("Enter quantity for %s: ", menu->items[choice - 1].name);
            scanf("%d", &quantity);

            if (quantity > 0) {
                menu->items[choice - 1].quantity += quantity;
                total += menu->items[choice - 1].price * quantity;
            } else {
                printf("Invalid quantity!\n");
            }
        } else {
            printf("Invalid choice! Try again.\n");
        }
    }

    printf("\nYour bill:\n");
    for (int i = 0; i < menu->count; i++) {
        if (menu->items[i].quantity > 0) {
            printf("%s x%d - $%.2f\n", menu->items[i].name, menu->items[i].quantity, menu->items[i].price * menu->items[i].quantity);
        }
    }
    printf("Total amount: $%.2f\n", total);
}

void generateBill(const Menu *menu) {
    printf("\nGenerating Bill...\n");
    printf("Please pay at the counter.\n");
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);

    // Define the menu items
    addItem(&cafeMenu, "Coffee", 2.50);
    addItem(&cafeMenu, "Tea", 1.75);
    addItem(&cafeMenu, "Sandwich", 5.00);
    addItem(&cafeMenu, "Cake", 3.25);
    addItem(&cafeMenu, "Pasta", 7.50);

    placeOrder(&cafeMenu);
    generateBill(&cafeMenu);

    return 0;
}