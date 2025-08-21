//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
    int quantity;
} MenuItem;

void displayMenu(MenuItem menu[], int itemCount) {
    printf("\n\n======= Cafe Menu =======\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("==========================\n");
}

void takeOrder(MenuItem menu[], int itemCount) {
    int choice, quantity;
    float total = 0.0;
    
    while (1) {
        printf("\nEnter the item number to order (0 to finish): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > itemCount) {
            printf("Invalid choice! Please select a valid item number.\n");
            continue;
        }
        
        printf("Enter quantity for %s: ", menu[choice - 1].name);
        scanf("%d", &quantity);
        
        if (quantity < 1) {
            printf("Quantity must be at least 1.\n");
            continue;
        }
        
        total += menu[choice - 1].price * quantity;
        printf("Added %d x %s to your order.\n", quantity, menu[choice - 1].name);
    }
    
    printf("\nTotal bill: $%.2f\n", total);
    printf("Thank you for your order!\n");
}

void populateMenu(MenuItem menu[]) {
    strcpy(menu[0].name, "Coffee");
    menu[0].price = 2.50;
    strcpy(menu[1].name, "Tea");
    menu[1].price = 1.75;
    strcpy(menu[2].name, "Sandwich");
    menu[2].price = 4.00;
    strcpy(menu[3].name, "Cake");
    menu[3].price = 3.50;
    strcpy(menu[4].name, "Juice");
    menu[4].price = 2.00;
}

int main() {
    MenuItem menu[MAX_ITEMS];
    int itemCount = 5; // Change this number if you add more items
    char choice;

    populateMenu(menu);

    while (1) {
        displayMenu(menu, itemCount);
        takeOrder(menu, itemCount);

        printf("Do you want to order again? (y/n): ");
        scanf(" %c", &choice);

        if (choice == 'n' || choice == 'N') {
            printf("Goodbye!\n");
            break;
        } else if (choice != 'y' && choice != 'Y') {
            printf("Invalid input! Exiting...\n");
            break;
        }
    }

    return 0;
}