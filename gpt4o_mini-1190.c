//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 20
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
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
    if (menu->count < MAX_ITEMS) {
        strncpy(menu->items[menu->count].name, name, MAX_NAME_LEN - 1);
        menu->items[menu->count].price = price;
        menu->items[menu->count].quantity = 0;
        menu->count++;
    } else {
        printf("Menu is full! Cannot add item.\n");
    }
}

void displayMenu(Menu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void takeOrder(Menu *menu) {
    int option, quantity;
    char cont;

    do {
        displayMenu(menu);
        printf("Select item number to order (1-%d): ", menu->count);
        scanf("%d", &option);
        if (option < 1 || option > menu->count) {
            printf("Invalid choice! Try again.\n");
            continue;
        }
        printf("Enter quantity for %s: ", menu->items[option - 1].name);
        scanf("%d", &quantity);
        menu->items[option - 1].quantity += quantity;

        printf("Do you want to order another item? (y/n): ");
        scanf(" %c", &cont);
    } while (cont == 'y' || cont == 'Y');
}

float calculateTotal(Menu *menu) {
    float total = 0.0f;
    for (int i = 0; i < menu->count; i++) {
        total += menu->items[i].quantity * menu->items[i].price;
    }
    return total;
}

void printBill(Menu *menu) {
    float total = calculateTotal(menu);
    printf("\n--- Bill ---\n");
    for (int i = 0; i < menu->count; i++) {
        if (menu->items[i].quantity > 0) {
            printf("%s x%d - $%.2f\n", menu->items[i].name, menu->items[i].quantity, 
                   menu->items[i].quantity * menu->items[i].price);
        }
    }
    printf("Total Amount Due: $%.2f\n", total);
}

void clearOrder(Menu *menu) {
    for (int i = 0; i < menu->count; i++) {
        menu->items[i].quantity = 0;
    }
    printf("Order cleared. Ready for new orders!\n");
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);
    addItem(&cafeMenu, "Coffee", 2.50);
    addItem(&cafeMenu, "Tea", 1.75);
    addItem(&cafeMenu, "Pastry", 3.00);
    addItem(&cafeMenu, "Sandwich", 5.00);
    addItem(&cafeMenu, "Salad", 4.50);

    char billChoice;
    do {
        takeOrder(&cafeMenu);
        printBill(&cafeMenu);
        
        printf("Would you like to clear the order for a new one? (y/n): ");
        scanf(" %c", &billChoice);
        if (billChoice == 'y' || billChoice == 'Y') {
            clearOrder(&cafeMenu);
        }
    } while (billChoice == 'y' || billChoice == 'Y');

    printf("Thank you for visiting our cafe!\n");
    return 0;
}