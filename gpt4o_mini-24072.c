//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Menu;

void initializeMenu(Menu *menu) {
    strcpy(menu->items[0].name, "Coffee");
    menu->items[0].price = 2.50;
    strcpy(menu->items[1].name, "Tea");
    menu->items[1].price = 1.75;
    strcpy(menu->items[2].name, "Sandwich");
    menu->items[2].price = 3.00;
    strcpy(menu->items[3].name, "Cake");
    menu->items[3].price = 2.00;
    menu->count = 4;
}

void displayMenu(Menu *menu) {
    printf("\n-------- Cafe Menu --------\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("---------------------------\n");
}

float calculateTotal(int *order, int orderCount, Menu *menu) {
    float total = 0.0;
    for (int i = 0; i < orderCount; i++) {
        total += menu->items[order[i]].price;
    }
    return total;
}

void processOrder(Menu *menu) {
    int order[MAX_ITEMS];
    int orderCount = 0;
    char choice[3];

    displayMenu(menu);
    
    while (1) {
        printf("Enter the item number to order (0 to finish): ");
        scanf("%s", choice);
        int itemNumber = atoi(choice);

        if (itemNumber == 0) {
            break;
        } else if (itemNumber > 0 && itemNumber <= menu->count) {
            order[orderCount++] = itemNumber - 1; // Store index of the item
            printf("Added %s to your order.\n", menu->items[itemNumber - 1].name);
        } else {
            printf("Invalid option. Please try again.\n");
        }
    }

    float total = calculateTotal(order, orderCount, menu);
    printf("\nYour total bill is: $%.2f\n", total);
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);

    printf("Welcome to the Cafe Billing System!\n");
    processOrder(&cafeMenu);

    printf("Thank you for your visit!\n");
    return 0;
}