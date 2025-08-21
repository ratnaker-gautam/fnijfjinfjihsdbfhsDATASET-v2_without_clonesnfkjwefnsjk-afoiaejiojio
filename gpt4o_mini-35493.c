//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

MenuItem menu[MAX_ITEMS];
int menuCount = 0;

// Function to add a new item to the menu
void addMenuItem(char *name, float price) {
    if (menuCount < MAX_ITEMS) {
        strcpy(menu[menuCount].name, name);
        menu[menuCount].price = price;
        menu[menuCount].quantity = 0; // Initialize quantity to 0
        menuCount++;
    } else {
        printf("Menu is full! Cannot add more items.\n");
    }
}

// Function to display the menu
void displayMenu() {
    printf("\n---- Cafe Menu ----\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("--------------------\n");
}

// Function to take an order
void takeOrder() {
    int itemNumber, orderQuantity;
    char anotherOrder;

    do {
        displayMenu();
        printf("Enter the item number to order: ");
        scanf("%d", &itemNumber);

        if (itemNumber < 1 || itemNumber > menuCount) {
            printf("Invalid item number. Please try again.\n");
            continue;
        }

        printf("Enter the quantity: ");
        scanf("%d", &orderQuantity);
        menu[itemNumber - 1].quantity += orderQuantity;

        printf("Do you want to order another item? (y/n): ");
        getchar(); // To consume the newline character
        anotherOrder = getchar();
    } while (anotherOrder == 'y' || anotherOrder == 'Y');
}

// Function to generate the bill
void generateBill() {
    float total = 0;
    printf("\n---- Your Bill ----\n");
    for (int i = 0; i < menuCount; i++) {
        if (menu[i].quantity > 0) {
            float itemCost = menu[i].price * menu[i].quantity;
            printf("%s (x%d) - $%.2f\n", menu[i].name, menu[i].quantity, itemCost);
            total += itemCost;
        }
    }
    printf("-------------------\n");
    printf("Total amount due: $%.2f\n", total);
    printf("-------------------\n");
}

int main() {
    addMenuItem("Espresso", 2.50);
    addMenuItem("Cappuccino", 3.00);
    addMenuItem("Latte", 3.50);
    addMenuItem("Sandwich", 5.00);
    addMenuItem("Salad", 4.50);
    addMenuItem("Cake", 2.50);

    char choice;

    do {
        printf("\nWelcome to the Cafe Billing System!\n");
        printf("1. Take Order\n");
        printf("2. Generate Bill\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf(" %c", &choice);

        switch (choice) {
            case '1':
                takeOrder();
                break;
            case '2':
                generateBill();
                break;
            case '3':
                printf("Thank you for visiting!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != '3');

    return 0;
}