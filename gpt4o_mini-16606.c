//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: complex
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
    MenuItem *items;
    int count;
} Order;

void addItemToMenu(MenuItem *menu, int *menuCount, const char *name, float price) {
    if (*menuCount < MAX_ITEMS) {
        strcpy(menu[*menuCount].name, name);
        menu[*menuCount].price = price;
        menu[*menuCount].quantity = 0;
        (*menuCount)++;
    } else {
        printf("Menu is full!\n");
    }
}

void displayMenu(MenuItem *menu, int menuCount) {
    printf("\nMenu:\n");
    printf("=====================================\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("=====================================\n");
}

void createOrder(Order *order) {
    order->items = (MenuItem *) malloc(MAX_ITEMS * sizeof(MenuItem));
    order->count = 0;
}

void addItemToOrder(Order *order, MenuItem *menu, int menuIndex, int quantity) {
    if (quantity > 0) {
        strcpy(order->items[order->count].name, menu[menuIndex].name);
        order->items[order->count].price = menu[menuIndex].price;
        order->items[order->count].quantity = quantity;
        order->count++;
    } else {
        printf("Quantity must be greater than zero.\n");
    }
}

void displayOrder(Order *order) {
    float total = 0.0;
    printf("\nYour Order Summary:\n");
    printf("=====================================\n");
    for (int i = 0; i < order->count; i++) {
        printf("%d. %s x%d - $%.2f\n", i + 1, order->items[i].name, order->items[i].quantity,
               order->items[i].price * order->items[i].quantity);
        total += order->items[i].price * order->items[i].quantity;
    }
    printf("=====================================\n");
    printf("Total Amount: $%.2f\n", total);
}

void clearOrder(Order *order) {
    free(order->items);
    order->items = NULL;
    order->count = 0;
}

int main() {
    MenuItem menu[MAX_ITEMS];
    int menuCount = 0;
    Order order;

    addItemToMenu(menu, &menuCount, "Coffee", 2.50);
    addItemToMenu(menu, &menuCount, "Tea", 1.75);
    addItemToMenu(menu, &menuCount, "Sandwich", 3.50);
    addItemToMenu(menu, &menuCount, "Cake", 4.00);
    addItemToMenu(menu, &menuCount, "Juice", 2.00);

    createOrder(&order);
    int choice, quantity;

    while (1) {
        displayMenu(menu, menuCount);
        printf("Select menu item (0 to finish order): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= menuCount) {
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            addItemToOrder(&order, menu, choice - 1, quantity);
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    displayOrder(&order);
    clearOrder(&order);

    return 0;
}