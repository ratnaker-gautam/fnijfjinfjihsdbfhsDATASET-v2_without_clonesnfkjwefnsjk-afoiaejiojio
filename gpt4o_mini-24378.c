//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

// Structure to store item details
struct MenuItem {
    char name[50];
    float price;
};

// Structure to store order details
struct Order {
    char itemName[50];
    int quantity;
};

// Function prototypes
void displayMenu(struct MenuItem menu[], int itemCount);
void addOrder(struct Order orders[], int *orderCount, struct MenuItem menu[], int itemCount);
void printBill(struct Order orders[], int orderCount, struct MenuItem menu[], int itemCount);
void initializeMenu(struct MenuItem menu[]);

int main() {
    struct MenuItem menu[MAX_ITEMS];
    struct Order orders[MAX_ITEMS];
    int orderCount = 0;
    int choice;

    // Initialize the menu
    initializeMenu(menu);

    do {
        printf("\n=== Welcome to Retro Cafe Billing System ===\n");
        printf("1. Display Menu\n");
        printf("2. Add Order\n");
        printf("3. Print Bill\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMenu(menu, 5);
                break;
            case 2:
                addOrder(orders, &orderCount, menu, 5);
                break;
            case 3:
                printBill(orders, orderCount, menu, 5);
                break;
            case 4:
                printf("Thank you for visiting Retro Cafe!\n");
                break;
            default:
                printf("Invalid Choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

// Function to initialize the menu
void initializeMenu(struct MenuItem menu[]) {
    strcpy(menu[0].name, "Coffee");
    menu[0].price = 2.50;
    
    strcpy(menu[1].name, "Tea");
    menu[1].price = 1.75;
    
    strcpy(menu[2].name, "Sandwich");
    menu[2].price = 5.00;
    
    strcpy(menu[3].name, "Cake");
    menu[3].price = 3.50;
    
    strcpy(menu[4].name, "Juice");
    menu[4].price = 2.00;
}

// Function to display the menu
void displayMenu(struct MenuItem menu[], int itemCount) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

// Function to add an order
void addOrder(struct Order orders[], int *orderCount, struct MenuItem menu[], int itemCount) {
    char itemName[50];
    int quantity;

    displayMenu(menu, itemCount);
    printf("Enter the name of the item: ");
    scanf("%s", itemName);
    
    printf("Enter the quantity: ");
    scanf("%d", &quantity);
    
    // Add order to the order list
    strcpy(orders[*orderCount].itemName, itemName);
    orders[*orderCount].quantity = quantity;
    (*orderCount)++;
    
    printf("Order for %d x %s added successfully!\n", quantity, itemName);
}

// Function to print the bill
void printBill(struct Order orders[], int orderCount, struct MenuItem menu[], int itemCount) {
    float total = 0.0;
    printf("\n--- Bill ---\n");
    for (int i = 0; i < orderCount; i++) {
        for (int j = 0; j < itemCount; j++) {
            if (strcmp(orders[i].itemName, menu[j].name) == 0) {
                float itemTotal = menu[j].price * orders[i].quantity;
                printf("%d x %s - $%.2f\n", orders[i].quantity, orders[i].itemName, itemTotal);
                total += itemTotal;
                break;
            }
        }
    }
    printf("Total Bill: $%.2f\n", total);
}