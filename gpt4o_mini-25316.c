//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 100
#define DISCOUNT_RATE 0.1 // 10% discount for bill over $50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} CafeMenu;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    MenuItem orderedItems[MAX_ITEMS];
    int orderedCount;
} Bill;

void initializeMenu(CafeMenu *menu) {
    menu->itemCount = 4;

    // Defining menu items
    strcpy(menu->items[0].name, "Espresso");
    menu->items[0].price = 3.00;
    strcpy(menu->items[1].name, "Latte");
    menu->items[1].price = 4.50;
    strcpy(menu->items[2].name, "Cappuccino");
    menu->items[2].price = 5.00;
    strcpy(menu->items[3].name, "Sandwich");
    menu->items[3].price = 7.00;
}

void displayMenu(const CafeMenu *menu) {
    printf("----- Cafe Menu -----\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("----------------------\n");
}

void takeOrder(const CafeMenu *menu, Bill *bill) {
    char choice;
    int itemNumber;

    printf("Enter customer name: ");
    fgets(bill->customerName, MAX_NAME_LENGTH, stdin);
    bill->customerName[strcspn(bill->customerName, "\n")] = 0; // Remove newline character

    bill->orderedCount = 0;

    do {
        printf("Select an item by number (1-%d) or 'q' to finish: ", menu->itemCount);
        choice = getchar();

        if (choice >= '1' && choice <= '0' + menu->itemCount) {
            itemNumber = choice - '1'; // Convert char to index
            bill->orderedItems[bill->orderedCount++] = menu->items[itemNumber];
            printf("Added %s to your order.\n", menu->items[itemNumber].name);
        }
        getchar(); // Consume the newline character after the number
    } while (choice != 'q' && bill->orderedCount < MAX_ITEMS);

    if (bill->orderedCount == 0) {
        printf("No items ordered. Exiting.\n");
        exit(0);
    }
}

float calculateTotal(const Bill *bill) {
    float total = 0.0;
    for (int i = 0; i < bill->orderedCount; i++) {
        total += bill->orderedItems[i].price;
    }
    if (total > 50.0) {
        total -= total * DISCOUNT_RATE; // Apply discount
    }
    return total;
}

void printBill(const Bill *bill) {
    printf("\n----- Bill Details -----\n");
    printf("Customer Name: %s\n", bill->customerName);
    printf("Items ordered:\n");
    for (int i = 0; i < bill->orderedCount; i++) {
        printf("- %s: $%.2f\n", bill->orderedItems[i].name, bill->orderedItems[i].price);
    }
    float total = calculateTotal(bill);
    printf("Total Amount: $%.2f\n", total);
    printf("-------------------------\n");
}

int main() {
    CafeMenu menu;
    Bill bill;
    
    initializeMenu(&menu);
    displayMenu(&menu);
    
    takeOrder(&menu, &bill);
    printBill(&bill);
    
    return 0;
}