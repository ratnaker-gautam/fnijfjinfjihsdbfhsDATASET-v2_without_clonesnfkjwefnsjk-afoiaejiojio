//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    MenuItem orderedItems[MAX_ITEMS];
    int itemCount;
    float totalBill;
} Bill;

void displayMenu(MenuItem menu[], int size) {
    printf("\n*** Café Menu ***\n");
    for(int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("0. Finish ordering\n");
}

void takeOrder(Bill *bill, MenuItem menu[], int size) {
    printf("Enter your name: ");
    fgets(bill->customerName, MAX_NAME_LENGTH, stdin);
    bill->customerName[strcspn(bill->customerName, "\n")] = 0; // Remove newline

    bill->itemCount = 0;
    bill->totalBill = 0.0;
    
    int choice;
    do {
        displayMenu(menu, size);
        printf("Choose an item number: ");
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= size) {
            bill->orderedItems[bill->itemCount] = menu[choice - 1];
            bill->totalBill += menu[choice - 1].price;
            bill->itemCount++;
            printf("Added %s to your order. (Current Total: $%.2f)\n", menu[choice - 1].name, bill->totalBill);
        } else if (choice != 0) {
            printf("Invalid choice, please try again.\n");
        }
    } while (choice != 0);
}

void printBill(Bill bill) {
    printf("\n*** Bill for %s ***\n", bill.customerName);
    for(int i = 0; i < bill.itemCount; i++) {
        printf("%s - $%.2f\n", bill.orderedItems[i].name, bill.orderedItems[i].price);
    }
    printf("Total Amount Due: $%.2f\n", bill.totalBill);
    printf("Thank you for sharing your moment with us!\n");
}

int main() {
    MenuItem menu[] = {
        {"Espresso", 3.00},
        {"Cappuccino", 4.50},
        {"Latte", 4.00},
        {"Mocha", 5.00},
        {"Tea", 2.50},
        {"Sandwich", 6.00},
        {"Cake", 3.50}
    };
    const int menuSize = sizeof(menu) / sizeof(menu[0]);

    Bill bill;
    char anotherOrder;

    do {
        takeOrder(&bill, menu, menuSize);
        printBill(bill);
        
        printf("Would you like to make another order? (y/n): ");
        getchar(); // Consume the newline from the previous input
        anotherOrder = getchar();
        
    } while (anotherOrder == 'y' || anotherOrder == 'Y');

    printf("Goodbye! May love brew eternal.\n");
    return 0;
}