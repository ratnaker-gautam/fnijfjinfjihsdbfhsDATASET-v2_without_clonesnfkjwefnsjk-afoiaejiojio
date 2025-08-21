//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct {
    char name[30];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
    float totalBill;
} CafeBill;

void displayMenu(MenuItem *menu, int count) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("------------------\n");
}

void initMenu(MenuItem *menu) {
    strcpy(menu[0].name, "Coffee");
    menu[0].price = 2.50;
    
    strcpy(menu[1].name, "Tea");
    menu[1].price = 2.00;

    strcpy(menu[2].name, "Sandwich");
    menu[2].price = 5.00;

    strcpy(menu[3].name, "Cake");
    menu[3].price = 3.50;

    strcpy(menu[4].name, "Juice");
    menu[4].price = 2.75;

    printf("Cafe menu initialized.\n");
}

void addItemToBill(CafeBill *bill, MenuItem item, int quantity) {
    if (bill->itemCount < MAX_ITEMS) {
        bill->items[bill->itemCount] = item;
        bill->items[bill->itemCount].quantity = quantity;
        bill->totalBill += item.price * quantity;
        bill->itemCount++;
    } else {
        printf("Bill can't hold more items.\n");
    }
}

void printBill(CafeBill *bill) {
    printf("\n--- Your Bill ---\n");
    for (int i = 0; i < bill->itemCount; i++) {
        printf("%s x%d - $%.2f\n", bill->items[i].name, bill->items[i].quantity, bill->items[i].quantity * bill->items[i].price);
    }
    printf("Total: $%.2f\n", bill->totalBill);
    printf("------------------\n");
}

int main() {
    MenuItem menu[MAX_ITEMS];
    CafeBill bill = { .itemCount = 0, .totalBill = 0.0 };

    initMenu(menu);
    int choice, quantity;

    while (1) {
        displayMenu(menu, 5);
        printf("Select an item by number (0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= 5) {
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            addItemToBill(&bill, menu[choice - 1], quantity);
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }

    printBill(&bill);
    return 0;
}