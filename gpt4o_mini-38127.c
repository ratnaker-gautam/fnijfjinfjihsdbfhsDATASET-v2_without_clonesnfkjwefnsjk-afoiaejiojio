//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: real-life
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
int menuItemCount = 0;

void addMenuItem(char *name, float price) {
    if (menuItemCount < MAX_ITEMS) {
        strcpy(menu[menuItemCount].name, name);
        menu[menuItemCount].price = price;
        menu[menuItemCount].quantity = 0; // Initialize quantity to 0
        menuItemCount++;
    } else {
        printf("Menu is Full! Cannot add more items.\n");
    }
}

void displayMenu() {
    printf("\n----- Cafe Menu -----\n");
    for (int i = 0; i < menuItemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("----------------------\n");
}

void takeOrder() {
    int order[MAX_ITEMS];
    int orderCount = 0;
    char choice[3];

    printf("Please select items by number (type 'done' to finish):\n");
    while (1) {
        displayMenu();
        printf("Enter the item number (or 'done' to finish): ");
        scanf("%s", choice);
        
        if (strcmp(choice, "done") == 0) {
            break;
        }

        int itemNumber = atoi(choice);
        if (itemNumber > 0 && itemNumber <= menuItemCount) {
            int quantity;
            printf("Enter the quantity for %s: ", menu[itemNumber - 1].name);
            scanf("%d", &quantity);
            menu[itemNumber - 1].quantity += quantity;
            order[orderCount] = itemNumber - 1; // Store index of the menu item
            orderCount++;
        } else {
            printf("Invalid item number! Please try again.\n");
        }
    }
    
    printf("\n--- Your Order Summary ---\n");
    float total = 0;
    for (int i = 0; i < orderCount; i++) {
        int index = order[i];
        printf("%d x %s @ $%.2f = $%.2f\n", menu[index].quantity, menu[index].name, menu[index].price, menu[index].quantity * menu[index].price);
        total += menu[index].quantity * menu[index].price;
    }
    printf("---------------------------\n");
    printf("Total Amount: $%.2f\n", total);
}

int main() {
    // Sample menu items
    addMenuItem("Espresso", 2.50);
    addMenuItem("Latte", 3.50);
    addMenuItem("Cappuccino", 3.00);
    addMenuItem("Mocha", 4.00);
    addMenuItem("Tea", 2.00);
    addMenuItem("Sandwich", 5.00);
    addMenuItem("Cake", 3.75);
    addMenuItem("Cookie", 1.50);

    while (1) {
        printf("\n--- Cafe Billing System ---\n");
        printf("1. Display Menu\n");
        printf("2. Take Order\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMenu();
                break;
            case 2:
                takeOrder();
                break;
            case 3:
                printf("Exiting the program. Thank you!\n");
                exit(0);
            default:
                printf("Invalid option! Please choose again.\n");
        }
    }

    return 0;
}