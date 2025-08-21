//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: immersive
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
int menuCount = 0;

void addItemToMenu(const char* name, float price) {
    if (menuCount < MAX_ITEMS) {
        strncpy(menu[menuCount].name, name, MAX_NAME_LENGTH);
        menu[menuCount].price = price;
        menu[menuCount].quantity = 0;
        menuCount++;
    } else {
        printf("Menu is full, cannot add more items.\n");
    }
}

void displayMenu() {
    printf("\n*** Cafe Menu ***\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("Enter 0 to finish ordering.\n");
}

void takeOrder(float* totalBill) {
    int choice;
    int quantity;
    
    while (1) {
        displayMenu();
        printf("Select an item by number (1 - %d): ", menuCount);
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        }
        
        if (choice < 1 || choice > menuCount) {
            printf("Invalid choice. Please select again.\n");
            continue;
        }
        
        printf("How many of %s would you like to order? ", menu[choice - 1].name);
        scanf("%d", &quantity);
        
        if (quantity < 0) {
            printf("Quantity cannot be negative. Please choose again.\n");
            continue;
        }

        menu[choice - 1].quantity += quantity;
        *totalBill += menu[choice - 1].price * quantity;
        printf("%d x %s added to the order.\n", quantity, menu[choice - 1].name);
    }
}

void printBill(float totalBill) {
    printf("\n*** Final Bill ***\n");
    for (int i = 0; i < menuCount; i++) {
        if (menu[i].quantity > 0) {
            printf("%d x %s - $%.2f\n", menu[i].quantity, menu[i].name, menu[i].price * menu[i].quantity);
        }
    }
    printf("Total Bill: $%.2f\n", totalBill);
}

void resetMenu() {
    for (int i = 0; i < menuCount; i++) {
        menu[i].quantity = 0;
    }
}

int main() {
    // Adding items to the menu
    addItemToMenu("Coffee", 3.50);
    addItemToMenu("Tea", 2.50);
    addItemToMenu("Sandwich", 5.00);
    addItemToMenu("Cake", 4.00);
    addItemToMenu("Juice", 3.00);

    float totalBill = 0.0;

    printf("Welcome to the Cafe Billing System!\n");
    takeOrder(&totalBill);
    printBill(totalBill);
    resetMenu();
    
    printf("Thank you for visiting our cafe!\n");
    return 0;
}