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
    int itemCount;
} CafeMenu;

void initializeMenu(CafeMenu *menu) {
    strcpy(menu->items[0].name, "Coffee");
    menu->items[0].price = 2.5;
    menu->items[0].quantity = 0;

    strcpy(menu->items[1].name, "Tea");
    menu->items[1].price = 2.0;
    menu->items[1].quantity = 0;

    strcpy(menu->items[2].name, "Sandwich");
    menu->items[2].price = 5.0;
    menu->items[2].quantity = 0;

    strcpy(menu->items[3].name, "Cake");
    menu->items[3].price = 3.5;
    menu->items[3].quantity = 0;

    menu->itemCount = 4;
}

void displayMenu(CafeMenu *menu) {
    printf("Cafe Menu:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("------------------------------------------------\n");
}

void placeOrder(CafeMenu *menu) {
    int choice, qty;
    printf("Enter item number to order (0 to finish): ");
    while (1) {
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > menu->itemCount) {
            printf("Invalid item. Please try again: ");
        } else {
            printf("Enter quantity for %s: ", menu->items[choice - 1].name);
            scanf("%d", &qty);
            menu->items[choice - 1].quantity += qty;
        }
        printf("Enter item number to order (0 to finish): ");
    }
}

void generateBill(CafeMenu *menu) {
    float total = 0.0;
    printf("Receipt:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < menu->itemCount; i++) {
        if (menu->items[i].quantity > 0) {
            float itemTotal = menu->items[i].quantity * menu->items[i].price;
            printf("%s x%d - $%.2f\n", menu->items[i].name, menu->items[i].quantity, itemTotal);
            total += itemTotal;
        }
    }
    printf("------------------------------------------------\n");
    printf("Total: $%.2f\n", total);
    printf("Thank you for visiting our cafe!\n");
}

void clearMenu(CafeMenu *menu) {
    for (int i = 0; i < menu->itemCount; i++) {
        menu->items[i].quantity = 0;
    }
}

int main() {
    CafeMenu menu;
    initializeMenu(&menu);
    int input;

    do {
        printf("\n1. Display Menu\n");
        printf("2. Place an Order\n");
        printf("3. Generate Bill\n");
        printf("4. Clear Order\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &input);

        switch (input) {
            case 1:
                displayMenu(&menu);
                break;
            case 2:
                placeOrder(&menu);
                break;
            case 3:
                generateBill(&menu);
                break;
            case 4:
                clearMenu(&menu);
                printf("Order cleared!\n");
                break;
            case 5:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (input != 5);

    return 0;
}