//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct {
    char name[30];
    float price;
} MenuItem;

MenuItem menu[MAX_ITEMS];
int itemCount = 0;

void initializeMenu() {
    // Hardcoding some menu items
    strcpy(menu[itemCount].name, "Coffee");
    menu[itemCount].price = 3.50;
    itemCount++;

    strcpy(menu[itemCount].name, "Tea");
    menu[itemCount].price = 2.50;
    itemCount++;

    strcpy(menu[itemCount].name, "Sandwich");
    menu[itemCount].price = 4.50;
    itemCount++;

    strcpy(menu[itemCount].name, "Cake");
    menu[itemCount].price = 2.00;
    itemCount++;

    strcpy(menu[itemCount].name, "Salad");
    menu[itemCount].price = 5.00;
    itemCount++;
}

void displayMenu() {
    printf("---- Cafe Menu ----\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("--------------------\n");
}

void takeOrder() {
    int choice;
    float total = 0.0;
    int quantity;
    
    while (1) {
        displayMenu();
        printf("Select an item (1-%d) or 0 to finish order: ", itemCount);
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > itemCount) {
            printf("Invalid choice. Please select again.\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &quantity);
        if (quantity < 0) {
            printf("Invalid quantity. Please select again.\n");
            continue;
        }

        total += menu[choice - 1].price * quantity;
        printf("Added %d x %s to your order. Current total: $%.2f\n", quantity, menu[choice - 1].name, total);
    }

    printf("Your total bill is: $%.2f\n", total);
}

void printReceipt(float total) {
    printf("----- Receipt -----\n");
    printf("Total amount due: $%.2f\n", total);
    printf("Thank you for visiting! Come again.\n");
    printf("-------------------\n");
}

int main() {
    int choice;

    initializeMenu();

    while (1) {
        printf("\nWelcome to the Cafe Billing System\n");
        printf("1. Place an order\n");
        printf("2. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                takeOrder();
                break;
            case 2:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid selection. Please try again.\n");
        }
    }

    return 0;
}