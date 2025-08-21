//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    int itemCount;
    int itemIndexes[MAX_ITEMS];
} Bill;

void displayMenu(Menu *menu) {
    printf("\nMenu:\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void initializeMenu(Menu *menu) {
    strcpy(menu->items[0].name, "Espresso");
    menu->items[0].price = 2.50;
    strcpy(menu->items[1].name, "Latte");
    menu->items[1].price = 3.75;
    strcpy(menu->items[2].name, "Cappuccino");
    menu->items[2].price = 4.00;
    strcpy(menu->items[3].name, "Mocha");
    menu->items[3].price = 4.50;
    strcpy(menu->items[4].name, "Tea");
    menu->items[4].price = 2.00;
    menu->count = 5;
}

void addItemToBill(Bill *bill, int itemIndex) {
    if (bill->itemCount < MAX_ITEMS) {
        bill->itemIndexes[bill->itemCount] = itemIndex;
        bill->itemCount++;
    } else {
        printf("Bill is full! Cannot add more items.\n");
    }
}

float calculateTotal(Menu *menu, Bill *bill) {
    float total = 0.0;
    for (int i = 0; i < bill->itemCount; i++) {
        total += menu->items[bill->itemIndexes[i]].price;
    }
    return total;
}

void printBill(Menu *menu, Bill *bill) {
    printf("\nBill Summary:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < bill->itemCount; i++) {
        printf("%s - $%.2f\n", menu->items[bill->itemIndexes[i]].name, menu->items[bill->itemIndexes[i]].price);
    }
    printf("------------------------------------------------\n");
    printf("Total Amount: $%.2f\n", calculateTotal(menu, bill));
}

int main() {
    Menu cafeMenu;
    Bill bill = {0};

    initializeMenu(&cafeMenu);
    
    int choice;
    char another;

    printf("Welcome to the C Cafe Billing System!\n");

    do {
        displayMenu(&cafeMenu);
        printf("Select an item (1-%d) to add to your bill: ", cafeMenu.count);
        scanf("%d", &choice);
        
        if (choice >= 1 && choice <= cafeMenu.count) {
            addItemToBill(&bill, choice - 1);
            printf("Item added to bill.\n");
        } else {
            printf("Invalid selection. Please try again.\n");
        }

        printf("Would you like to add another item? (y/n): ");
        scanf(" %c", &another);
    } while (another == 'y' || another == 'Y');

    printBill(&cafeMenu, &bill);

    printf("Thank you for visiting C Cafe!\n");

    return 0;
}