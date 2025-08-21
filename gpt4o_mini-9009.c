//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30
#define MAX_CUSTOMER_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    char customerName[MAX_CUSTOMER_NAME_LENGTH];
    MenuItem items[MAX_ITEMS];
    int itemCount; 
    float total;
} Bill;

void printMenu(MenuItem menu[], int size) {
    printf("\nMenu:\n");
    for(int i = 0; i < size; i++) {
        printf("%d. %s -> $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void createBill(Bill *bill, MenuItem menu[], int size) {
    printf("Enter customer name: ");
    fgets(bill->customerName, MAX_CUSTOMER_NAME_LENGTH, stdin);
    bill->customerName[strcspn(bill->customerName, "\n")] = 0; // Remove newline

    bill->itemCount = 0;
    bill->total = 0.0;

    int choice;
    do {
        printMenu(menu, size);
        printf("Select menu item by number (0 to finish): ");
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= size) {
            bill->items[bill->itemCount] = menu[choice - 1];
            bill->total += menu[choice - 1].price;
            bill->itemCount++;
            printf("Added %s to the bill. Current total: $%.2f\n", menu[choice - 1].name, bill->total);
        } else if (choice != 0) {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0 && bill->itemCount < MAX_ITEMS);

    printf("\nBill Summary for %s:\n", bill->customerName);
    for (int i = 0; i < bill->itemCount; i++) {
        printf("- %s -> $%.2f\n", bill->items[i].name, bill->items[i].price);
    }
    printf("Total: $%.2f\n", bill->total);
}

void printGoodbye() {
    printf("Thank you for visiting our cafe! Have a great day!\n");
}

int main() {
    MenuItem menu[] = {
        {"Coffee", 2.50},
        {"Tea", 1.75},
        {"Sandwich", 3.50},
        {"Salad", 4.00},
        {"Cake", 2.25}
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);
    
    Bill bill;

    while (1) {
        createBill(&bill, menu, menuSize);
        printGoodbye();

        char choice;
        printf("Do you want to create another bill? (y/n): ");
        while ((getchar()) != '\n'); // Clear input buffer
        scanf("%c", &choice);
        
        if (choice != 'y' && choice != 'Y') {
            break;
        }
    }
    
    return 0;
}