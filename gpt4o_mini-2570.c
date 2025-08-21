//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10
#define MAX_LENGTH 50

// Define a structure to hold item information
typedef struct {
    char name[MAX_LENGTH];
    float price;
} MenuItem;

// Function to initialize the menu items
void initializeMenu(MenuItem menu[]) {
    snprintf(menu[0].name, MAX_LENGTH, "Coffee");
    menu[0].price = 2.50;

    snprintf(menu[1].name, MAX_LENGTH, "Tea");
    menu[1].price = 1.50;

    snprintf(menu[2].name, MAX_LENGTH, "Sandwich");
    menu[2].price = 3.50;

    snprintf(menu[3].name, MAX_LENGTH, "Cake");
    menu[3].price = 4.00;

    snprintf(menu[4].name, MAX_LENGTH, "Juice");
    menu[4].price = 1.75;

    // Initialize other items if needed up to MAX_ITEMS
}

// Function to display the menu to the user
void displayMenu(MenuItem menu[], int itemCount) {
    printf("==== Cafe Menu ====\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("====================\n");
}

// Function to calculate the total bill
float calculateTotal(int orders[], int quantities[], int itemCount, MenuItem menu[]) {
    float total = 0.0;
    for (int i = 0; i < itemCount; i++) {
        if (quantities[i] > 0) {
            total += menu[orders[i]].price * quantities[i];
        }
    }
    return total;
}

// Function to print the bill
void printBill(int orders[], int quantities[], int itemCount, MenuItem menu[]) {
    printf("\n==== Bill ====\n");
    for (int i = 0; i < itemCount; i++) {
        if (quantities[i] > 0) {
            printf("%s (x%d) - $%.2f\n", menu[orders[i]].name, quantities[i],
                   menu[orders[i]].price * quantities[i]);
        }
    }
    printf("--------------------\n");
}

int main() {
    MenuItem menu[MAX_ITEMS];
    int orders[MAX_ITEMS] = {0};   // Store the index of ordered items
    int quantities[MAX_ITEMS] = {0}; // Store quantities of each ordered item

    // Initialize menu items
    initializeMenu(menu);

    int choice;
    int totalItems = 5; // Adjust according to the initialized items
    int orderCount = 0;

    // Continuously take orders until the user decides to stop
    while (1) {
        displayMenu(menu, totalItems);
        printf("Please enter the item number to order (0 to finish): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            break; // Exit if user enters 0
        }

        if (choice < 1 || choice > totalItems) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }

        // Ask for the quantity of the selected item
        printf("How many of %s would you like? ", menu[choice - 1].name);
        int quantity;
        scanf("%d", &quantity);
        
        // Update orders and quantities
        orders[orderCount] = choice - 1;
        quantities[orderCount++] = quantity;
        printf("Added %d of %s to your order.\n", quantity, menu[choice - 1].name);
    }

    // Print the final bill
    float total = calculateTotal(orders, quantities, orderCount, menu);
    printBill(orders, quantities, orderCount, menu);
    printf("Total Amount Due: $%.2f\n", total);

    return 0;
}