//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

MenuItem menu[MAX_ITEMS];
int menuSize = 0;

void addMenuItem(char *name, float price) {
    if (menuSize < MAX_ITEMS) {
        strcpy(menu[menuSize].name, name);
        menu[menuSize].price = price;
        menu[menuSize].quantity = 0; // Initialize quantity to 0
        menuSize++;
        printf("Added: %s - $%.2f\n", name, price);
    } else {
        printf("Menu is full!\n");
    }
}

void displayMenu() {
    printf("Cafe Menu:\n");
    for (int i = 0; i < menuSize; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("\n");
}

void takeOrder() {
    int itemNumber, quantity;
    char anotherOrder;

    while (1) {
        displayMenu();
        printf("Enter item number to order (1-%d): ", menuSize);
        scanf("%d", &itemNumber);
        
        if (itemNumber < 1 || itemNumber > menuSize) {
            printf("Invalid item number. Please try again.\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &quantity);
        if (quantity <= 0) {
            printf("Quantity must be greater than 0.\n");
            continue;
        }

        menu[itemNumber - 1].quantity += quantity;

        printf("Order added: %s x%d\n", menu[itemNumber - 1].name, quantity);
        
        printf("Would you like to order another item? (y/n): ");
        scanf(" %c", &anotherOrder);
        if (anotherOrder != 'y') {
            break;
        }
    }
}

void calculateBill() {
    float total = 0.0;
    printf("\nYour Bill:\n");
    for (int i = 0; i < menuSize; i++) {
        if (menu[i].quantity > 0) {
            float itemTotal = menu[i].price * menu[i].quantity;
            printf("%s x%d - $%.2f\n", menu[i].name, menu[i].quantity, itemTotal);
            total += itemTotal;
        }
    }
    printf("Total amount due: $%.2f\n", total);
}

void resetOrder() {
    for (int i = 0; i < menuSize; i++) {
        menu[i].quantity = 0;
    }
    printf("Order has been reset.\n");
}

int main() {
    addMenuItem("Coffee", 2.50);
    addMenuItem("Tea", 1.75);
    addMenuItem("Sandwich", 5.00);
    addMenuItem("Cake", 3.00);
    addMenuItem("Juice", 3.50);

    int choice;

    while (1) {
        printf("\nCafe Billing System\n");
        printf("1. Place Order\n");
        printf("2. Calculate Bill\n");
        printf("3. Reset Order\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                takeOrder();
                break;
            case 2:
                calculateBill();
                break;
            case 3:
                resetOrder();
                break;
            case 4:
                printf("Thank you for visiting! Goodbye.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}