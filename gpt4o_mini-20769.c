//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
    int stock;
} MenuItem;

MenuItem menu[MAX_ITEMS];
int itemCount = 0;

void initializeMenu() {
    // Initialize sample menu items
    strcpy(menu[itemCount].name, "Coffee");
    menu[itemCount].price = 2.5;
    menu[itemCount].stock = 100;
    itemCount++;

    strcpy(menu[itemCount].name, "Tea");
    menu[itemCount].price = 1.5;
    menu[itemCount].stock = 100;
    itemCount++;

    strcpy(menu[itemCount].name, "Sandwich");
    menu[itemCount].price = 4.0;
    menu[itemCount].stock = 50;
    itemCount++;

    strcpy(menu[itemCount].name, "Pastry");
    menu[itemCount].price = 3.0;
    menu[itemCount].stock = 30;
    itemCount++;
}

void displayMenu() {
    printf("\nMenu:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f (Stock: %d)\n", i + 1, menu[i].name, menu[i].price, menu[i].stock);
    }
    printf("0. Exit\n");
}

void placeOrder() {
    int choice, quantity;
    float total = 0.0;
    
    while (1) {
        displayMenu();
        printf("Select an item (1-%d to order, 0 to finish): ", itemCount);
        scanf("%d", &choice);

        if (choice == 0) {
            break; // Exit ordering

        } else if (choice < 1 || choice > itemCount) {
            printf("Invalid choice. Please select again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu[choice - 1].name);
        scanf("%d", &quantity);
        
        if (quantity > menu[choice - 1].stock) {
            printf("We don't have enough stock for that item.\n");
            continue;
        }

        // Update stock and calculate total
        menu[choice - 1].stock -= quantity;
        total += menu[choice - 1].price * quantity;
        printf("Added %d x %s to your order.\n", quantity, menu[choice - 1].name);
    }

    printf("Total amount: $%.2f\n", total);
    
    // Ask if user wants to add tax
    char addTax;
    printf("Do you want to add a tax of 10%%? (y/n): ");
    scanf(" %c", &addTax);
    
    if (addTax == 'y' || addTax == 'Y') {
        total *= 1.10; // Adding 10% tax
        printf("Total amount after tax: $%.2f\n", total);
    }

    printf("Thank you for your order!\n");
}

int main() {
    initializeMenu();
    
    while (1) {
        printf("\nWelcome to the Cafe Billing System\n");
        printf("1. Place Order\n");
        printf("2. View Menu\n");
        printf("0. Exit\n");
        printf("Select an option: ");
        
        int option;
        scanf("%d", &option);
        
        switch (option) {
            case 1:
                placeOrder();
                break;
            case 2:
                displayMenu();
                break;
            case 0:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }
    
    return 0;
}