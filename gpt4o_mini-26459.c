//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 20
#define MAX_NAME_LENGTH 100
#define MAX_BILL_HISTORY 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    int itemCount;
    MenuItem items[MAX_ITEMS];
} CafeMenu;

typedef struct {
    char itemName[MAX_NAME_LENGTH];
    int quantity;
} BillItem;

typedef struct {
    BillItem billItems[MAX_ITEMS];
    int itemCount;
} CustomerBill;

CafeMenu createMenu();
void displayMenu(CafeMenu menu);
void addItemToBill(CustomerBill *bill, const char *itemName, int quantity);
void displayBill(CustomerBill bill);
void generateReceipt(CustomerBill bill, float taxRate, float discountRate);

int main() {
    CafeMenu menu = createMenu();
    CustomerBill bill;
    bill.itemCount = 0;

    int choice, quantity;
    char itemName[MAX_NAME_LENGTH];
    float taxRate = 0.1;      // 10% Tax
    float discountRate = 0.05; // 5% Discount on total

    while (1) {
        printf("\n==========================\n");
        printf("Welcome to the C Cafe!\n");
        printf("1. Display Menu\n");
        printf("2. Add Item to Bill\n");
        printf("3. Display Bill\n");
        printf("4. Generate Receipt\n");
        printf("5. Exit\n");
        printf("==========================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMenu(menu);
                break;
            case 2:
                printf("Enter item name: ");
                scanf("%s", itemName);
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                addItemToBill(&bill, itemName, quantity);
                break;
            case 3:
                displayBill(bill);
                break;
            case 4:
                generateReceipt(bill, taxRate, discountRate);
                break;
            case 5:
                printf("Thank you for visiting C Cafe! Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}

CafeMenu createMenu() {
    CafeMenu menu;
    menu.itemCount = 5;

    strcpy(menu.items[0].name, "Coffee");
    menu.items[0].price = 3.50;
    strcpy(menu.items[1].name, "Tea");
    menu.items[1].price = 2.50;
    strcpy(menu.items[2].name, "Sandwich");
    menu.items[2].price = 5.00;
    strcpy(menu.items[3].name, "Cake");
    menu.items[3].price = 4.00;
    strcpy(menu.items[4].name, "Juice");
    menu.items[4].price = 3.00;

    return menu;
}

void displayMenu(CafeMenu menu) {
    printf("\nCafe Menu:\n");
    for (int i = 0; i < menu.itemCount; i++) {
        printf("%s - $%.2f\n", menu.items[i].name, menu.items[i].price);
    }
}

void addItemToBill(CustomerBill *bill, const char *itemName, int quantity) {
    int found = 0;
    for (int i = 0; i < bill->itemCount; i++) {
        if (strcmp(bill->billItems[i].itemName, itemName) == 0) {
            bill->billItems[i].quantity += quantity;
            found = 1;
            break;
        }
    }
    if (!found) {
        strcpy(bill->billItems[bill->itemCount].itemName, itemName);
        bill->billItems[bill->itemCount].quantity = quantity;
        bill->itemCount++;
    }
    printf("Added %d x %s to your bill.\n", quantity, itemName);
}

void displayBill(CustomerBill bill) {
    printf("\nCurrent Bill:\n");
    for (int i = 0; i < bill.itemCount; i++) {
        printf("%s x %d\n", bill.billItems[i].itemName, bill.billItems[i].quantity);
    }
}

void generateReceipt(CustomerBill bill, float taxRate, float discountRate) {
    float total = 0.0;
    printf("\nReceipt:\n");
    for (int i = 0; i < bill.itemCount; i++) {
        float itemPrice = 0.0;
        if (strcmp(bill.billItems[i].itemName, "Coffee") == 0) itemPrice = 3.50;
        if (strcmp(bill.billItems[i].itemName, "Tea") == 0) itemPrice = 2.50;
        if (strcmp(bill.billItems[i].itemName, "Sandwich") == 0) itemPrice = 5.00;
        if (strcmp(bill.billItems[i].itemName, "Cake") == 0) itemPrice = 4.00;
        if (strcmp(bill.billItems[i].itemName, "Juice") == 0) itemPrice = 3.00;

        float lineTotal = itemPrice * bill.billItems[i].quantity;
        total += lineTotal;
        printf("%s x %d = $%.2f\n", bill.billItems[i].itemName, bill.billItems[i].quantity, lineTotal);
    }
    
    total += total * taxRate;
    total -= total * discountRate;
    printf("Total after tax and discounts: $%.2f\n", total);
}