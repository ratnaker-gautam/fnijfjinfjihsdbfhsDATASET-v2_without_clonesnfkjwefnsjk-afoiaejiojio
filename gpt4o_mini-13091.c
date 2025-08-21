//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char itemName[50];
    float price;
    int quantity;
} MenuItem;

MenuItem menu[MAX_ITEMS];
int itemCount = 0;

void addMenuItem(const char *name, float price) {
    strcpy(menu[itemCount].itemName, name);
    menu[itemCount].price = price;
    menu[itemCount].quantity = 0;
    itemCount++;
}

void displayMenu() {
    printf("\n------- Cafe Menu -------\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].itemName, menu[i].price);
    }
    printf("-------------------------\n");
}

void takeOrder() {
    int choice, quantity;
    char moreItems;
    
    do {
        printf("Enter item number to order: ");
        scanf("%d", &choice);
        
        if (choice < 1 || choice > itemCount) {
            printf("Invalid item number. Please try again.\n");
            continue;
        }
        
        printf("Enter quantity for %s: ", menu[choice - 1].itemName);
        scanf("%d", &quantity);
        
        menu[choice - 1].quantity += quantity;
        
        printf("Would you like to order another item? (y/n): ");
        scanf(" %c", &moreItems);
        
    } while (moreItems == 'y' || moreItems == 'Y');
}

void printReceipt() {
    float totalBill = 0.0f;
    printf("\n------- Receipt -------\n");
    for (int i = 0; i < itemCount; i++) {
        if (menu[i].quantity > 0) {
            float itemTotal = menu[i].price * menu[i].quantity;
            printf("%s (x%d) - $%.2f\n", menu[i].itemName, menu[i].quantity, itemTotal);
            totalBill += itemTotal;
        }
    }
    printf("-----------------------\n");
    printf("Total Bill: $%.2f\n", totalBill);
    printf("Thank you for visiting!\n");
}

int main() {
    // Add items to the menu
    addMenuItem("Coffee", 2.50);
    addMenuItem("Tea", 2.00);
    addMenuItem("Croissant", 3.00);
    addMenuItem("Sandwich", 5.00);
    addMenuItem("Cake", 4.00);
    
    while (1) {
        displayMenu();
        takeOrder();
        
        char cont;
        printf("Would you like to finalize your order? (y/n): ");
        scanf(" %c", &cont);
        
        if (cont == 'y' || cont == 'Y') {
            printReceipt();
            break;
        }
    }

    return 0;
}