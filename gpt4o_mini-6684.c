//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct MenuItem {
    char name[50];
    float price;
};

struct Order {
    struct MenuItem menuItems[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int itemCount;
};

void displayMenu(struct MenuItem menu[], int size) {
    printf("Welcome to the Enchanted Cafe!\n");
    printf("Here is our magical menu:\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("--------------------------------------------------\n");
}

void takeOrder(struct Order *order, struct MenuItem menu[], int size) {
    int itemNumber, quantity;
    char choice;

    do {
        printf("Enter the item number you wish to order (1-%d): ", size);
        scanf("%d", &itemNumber);
        if (itemNumber < 1 || itemNumber > size) {
            printf("Invalid item number! Please try again.\n");
            continue;
        }
        printf("Enter the quantity for '%s': ", menu[itemNumber - 1].name);
        scanf("%d", &quantity);

        // Record the item and quantities
        order->menuItems[order->itemCount] = menu[itemNumber - 1];
        order->quantities[order->itemCount] = quantity;
        order->itemCount++;

        printf("Would you like to order another item? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');
}

float calculateTotal(struct Order order) {
    float total = 0.0;
    for (int i = 0; i < order.itemCount; i++) {
        total += order.menuItems[i].price * order.quantities[i];
    }
    return total;
}

void printReceipt(struct Order order) {
    printf("\n------- Enchanted Cafe Receipt -------\n");
    for (int i = 0; i < order.itemCount; i++) {
        printf("%s (x%d) - $%.2f\n", order.menuItems[i].name, order.quantities[i], 
               order.menuItems[i].price * order.quantities[i]);
    }
    float total = calculateTotal(order);
    printf("Total amount payable: $%.2f\n", total);
    printf("--------------------------------------\n");
    printf("Thank you for your visit! See you again!\n");
}

int main() {
    struct MenuItem menu[] = {
        {"Magic Brew", 3.50},
        {"Dragonfruit Smoothie", 4.25},
        {"Pixie Snack Platter", 8.00},
        {"Unicorn Horn Cake", 5.75},
        {"Enchanting Herbal Tea", 2.50}
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    struct Order order;
    order.itemCount = 0;

    displayMenu(menu, menuSize);
    takeOrder(&order, menu, menuSize);
    printReceipt(order);

    return 0;
}