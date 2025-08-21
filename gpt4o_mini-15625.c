//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

// Structure to hold menu item details
typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

// Structure to hold the billing information
typedef struct {
    MenuItem items[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int totalItems;
} Bill;

// Function to initialize Menu
void initializeMenu(MenuItem menu[], int *item_count) {
    strcpy(menu[0].name, "Espresso");
    menu[0].price = 3.00;

    strcpy(menu[1].name, "Cappuccino");
    menu[1].price = 4.50;

    strcpy(menu[2].name, "Latte");
    menu[2].price = 4.00;

    strcpy(menu[3].name, "Mocha");
    menu[3].price = 4.75;

    strcpy(menu[4].name, "Tea");
    menu[4].price = 2.50;

    *item_count = 5;  // Total items in the menu
}

// Function to display the menu
void displayMenu(MenuItem menu[], int item_count) {
    printf("***** Cafe Menu *****\n");
    for(int i = 0; i < item_count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("********************\n");
}

// Function to create a bill
void createBill(Bill *bill) {
    bill->totalItems = 0;
}

// Function to add an item to the bill
void addItemToBill(Bill *bill, MenuItem item, int quantity) {
    bill->items[bill->totalItems] = item;
    bill->quantities[bill->totalItems] = quantity;
    bill->totalItems++;
}

// Function to calculate total bill amount
float calculateTotal(Bill bill) {
    float total = 0.0;
    for(int i = 0; i < bill.totalItems; i++) {
        total += bill.items[i].price * bill.quantities[i];
    }
    return total;
}

// Function to print the bill
void printBill(Bill bill) {
    printf("\n***** Your Bill *****\n");
    for(int i = 0; i < bill.totalItems; i++) {
        printf("%s - Quantity: %d - Total: $%.2f\n", 
              bill.items[i].name, 
              bill.quantities[i], 
              bill.items[i].price * bill.quantities[i]);
    }
    printf("\nTotal Amount: $%.2f\n", calculateTotal(bill));
    printf("*********************\n");
}

int main() {
    MenuItem menu[MAX_ITEMS];
    Bill bill;
    int item_count;
    initializeMenu(menu, &item_count);
    
    int choice, quantity;
    char more;

    createBill(&bill);

    do {
        displayMenu(menu, item_count);
        printf("Enter the menu item number to order: ");
        scanf("%d", &choice);

        if (choice < 1 || choice > item_count) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &quantity);

        addItemToBill(&bill, menu[choice - 1], quantity);

        printf("Do you want to order more items? (y/n): ");
        scanf(" %c", &more);
    } while (more == 'y' || more == 'Y');

    printBill(bill);

    return 0;
}