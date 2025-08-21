//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct {
    char name[30];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    char customerName[30];
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Bill;

void displayMenu(MenuItem menu[], int size) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("------------------\n");
}

void addItemToBill(Bill *bill, MenuItem menu[], int itemIndex, int quantity) {
    if (bill->itemCount < MAX_ITEMS) {
        bill->items[bill->itemCount] = menu[itemIndex];
        bill->items[bill->itemCount].quantity = quantity;
        bill->itemCount++;
    } else {
        printf("Cannot add more items to the bill. Maximum limit reached.\n");
    }
}

void calculateTotal(Bill *bill, float *totalAmount) {
    *totalAmount = 0;
    for (int i = 0; i < bill->itemCount; i++) {
        *totalAmount += bill->items[i].price * bill->items[i].quantity;
    }
}

void printBill(Bill *bill) {
    printf("\n--- Bill for %s ---\n", bill->customerName);
    float totalAmount = 0;
    for (int i = 0; i < bill->itemCount; i++) {
        float itemTotal = bill->items[i].price * bill->items[i].quantity;
        printf("%s x%d: $%.2f\n", bill->items[i].name, bill->items[i].quantity, itemTotal);
        totalAmount += itemTotal;
    }
    printf("----------------------\n");
    printf("Total Amount: $%.2f\n", totalAmount);
}

int main() {
    MenuItem menu[] = {
        {"Espresso", 3.00},
        {"Cappuccino", 4.50},
        {"Latte", 4.00},
        {"Mocha", 4.20},
        {"Tea", 2.00},
        {"Sandwich", 5.00},
        {"Cake", 3.50},
        {"Cookies", 2.50}
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    Bill bill;
    bill.itemCount = 0;
    
    printf("Enter customer name: ");
    fgets(bill.customerName, sizeof(bill.customerName), stdin);
    bill.customerName[strcspn(bill.customerName, "\n")] = 0; // Removing newline character

    int choice, quantity;
    do {
        displayMenu(menu, menuSize);
        printf("Select an item (1-%d) or 0 to finish: ", menuSize);
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= menuSize) {
            printf("Enter quantity for %s: ", menu[choice - 1].name);
            scanf("%d", &quantity);
            addItemToBill(&bill, menu, choice - 1, quantity);
        } else if (choice != 0) {
            printf("Invalid selection! Please try again.\n");
        }

    } while (choice != 0);

    float totalAmount = 0;
    calculateTotal(&bill, &totalAmount);
    printBill(&bill);

    return 0;
}