//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 5

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    char customerName[50];
    int itemsOrdered[MAX_ITEMS];
    int itemCount;
    float total;
} CustomerBill;

MenuItem menu[MAX_ITEMS];
CustomerBill customers[MAX_CUSTOMERS];
int menuCount = 0;

void initializeMenu() {
    strcpy(menu[0].name, "Coffee");
    menu[0].price = 2.5;
    strcpy(menu[1].name, "Tea");
    menu[1].price = 2.0;
    strcpy(menu[2].name, "Sandwich");
    menu[2].price = 5.0;
    strcpy(menu[3].name, "Cake");
    menu[3].price = 3.0;
    strcpy(menu[4].name, "Juice");
    menu[4].price = 3.5;
    menuCount = 5;
}

void displayMenu() {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("------------------\n");
}

int addItemToCustomer(int customerIndex) {
    int itemIndex;
    printf("Select item by number (or 0 to finish): ");
    scanf("%d", &itemIndex);
    
    if (itemIndex == 0) {
        return 0; // finish ordering
    } else if (itemIndex < 1 || itemIndex > menuCount) {
        printf("Invalid selection! Try again.\n");
        return 1; // continue ordering
    }

    int itemId = itemIndex - 1;
    customers[customerIndex].itemsOrdered[customers[customerIndex].itemCount] = itemId;
    customers[customerIndex].total += menu[itemId].price;
    customers[customerIndex].itemCount++;
    printf("Added %s to your order.\n", menu[itemId].name);
    return 1; // continue ordering
}

void printBill(int customerIndex) {
    printf("\n--- Bill for %s ---\n", customers[customerIndex].customerName);
    for (int i = 0; i < customers[customerIndex].itemCount; i++) {
        printf("%s - $%.2f\n", menu[customers[customerIndex].itemsOrdered[i]].name, menu[customers[customerIndex].itemsOrdered[i]].price);
    }
    printf("Total: $%.2f\n", customers[customerIndex].total);
    printf("--------------------\n");
}

int main() {
    int numCustomers = 0;

    initializeMenu();
    
    printf("Welcome to the Cafe Billing System!\n");
    while (numCustomers < MAX_CUSTOMERS) {
        printf("Enter your name (or type 'exit' to quit): ");
        scanf("%s", customers[numCustomers].customerName);

        if (strcmp(customers[numCustomers].customerName, "exit") == 0) {
            break;
        }

        customers[numCustomers].itemCount = 0;
        customers[numCustomers].total = 0.0f;

        int continueOrdering = 1;
        while (continueOrdering) {
            displayMenu();
            continueOrdering = addItemToCustomer(numCustomers);
        }

        printBill(numCustomers);
        numCustomers++;
    }

    printf("Thank you for visiting our cafe!\n");
    return 0;
}