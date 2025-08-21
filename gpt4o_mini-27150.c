//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} CaféMenu;

void displayMenu(CaféMenu *menu) {
    printf("\n--- Café Menu ---\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f (Available: %d)\n", i + 1, menu->items[i].name, menu->items[i].price, menu->items[i].quantity);
    }
    printf("------------------\n");
}

void addMenuItem(CaféMenu *menu, char *name, float price, int quantity) {
    if (menu->count < MAX_ITEMS) {
        strcpy(menu->items[menu->count].name, name);
        menu->items[menu->count].price = price;
        menu->items[menu->count].quantity = quantity;
        menu->count++;
    } else {
        printf("Menu is full, cannot add more items.\n");
    }
}

void takeOrder(CaféMenu *menu) {
    char orderedItem[NAME_LENGTH];
    int quantityOrdered;
    float total = 0.0;

    printf("Enter the name of the item you would like to order: ");
    scanf("%s", orderedItem);
    
    for (int i = 0; i < menu->count; i++) {
        if (strcmp(menu->items[i].name, orderedItem) == 0) {
            printf("Enter quantity: ");
            scanf("%d", &quantityOrdered);
            if (quantityOrdered <= menu->items[i].quantity) {
                total += menu->items[i].price * quantityOrdered;
                menu->items[i].quantity -= quantityOrdered;
                printf("%s x%d added to your order.\n", menu->items[i].name, quantityOrdered);
            } else {
                printf("Sorry, only %d of %s available.\n", menu->items[i].quantity, menu->items[i].name);
            }
            return;
        }
    }
    printf("Item not found.\n");
}

void printReceipt(float total) {
    printf("\n--- Receipt ---\n");
    printf("Total Amount: $%.2f\n", total);
    printf("----------------\n");
}

int main() {
    CaféMenu menu;
    menu.count = 0;

    addMenuItem(&menu, "Coffee", 2.50, 50);
    addMenuItem(&menu, "Tea", 1.75, 30);
    addMenuItem(&menu, "Cake", 3.00, 20);
    addMenuItem(&menu, "Sandwich", 4.50, 15);
    addMenuItem(&menu, "Juice", 2.00, 25);

    int option;
    float totalAmount = 0.0;

    while(1) {
        printf("\n--- Café Billing System ---\n");
        displayMenu(&menu);
        printf("1. Order\n2. Exit\nSelect an option: ");
        scanf("%d", &option);
        if(option == 1) {
            takeOrder(&menu);
        } else if(option == 2) {
            printReceipt(totalAmount);
            break;
        } else {
            printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}