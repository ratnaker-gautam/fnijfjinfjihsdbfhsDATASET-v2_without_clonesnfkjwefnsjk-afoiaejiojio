//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

// Data structure to hold menu items
typedef struct {
    char name[50];
    int price;
} MenuItem;

// Function to initialize the menu items
void initMenuItems(MenuItem menuItems[]) {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        strcpy(menuItems[i].name, "");
        menuItems[i].price = 0;
    }
}

// Function to add a menu item
void addMenuItem(MenuItem menuItems[], int numItems, char* name, int price) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Max menu items reached\n");
        return;
    }
    strcpy(menuItems[numItems].name, name);
    menuItems[numItems].price = price;
    numItems++;
}

// Function to display the menu
void displayMenu(MenuItem menuItems[], int numItems) {
    int i;
    for (i = 0; i < numItems; i++) {
        printf("%d. %s - $%d\n", i+1, menuItems[i].name, menuItems[i].price);
    }
}

// Function to take customer order
void takeOrder(MenuItem menuItems[], int numItems) {
    int choice;
    printf("Enter your choice (1-%d): ", numItems);
    scanf("%d", &choice);
    printf("You ordered %s for $%d\n", menuItems[choice-1].name, menuItems[choice-1].price);
}

// Function to calculate total bill
int calculateBill(MenuItem menuItems[], int numItems, int numOrders) {
    int i, total = 0;
    for (i = 0; i < numOrders; i++) {
        total += menuItems[i].price;
    }
    return total;
}

// Main function
int main() {
    MenuItem menuItems[MAX_ITEMS];
    int numItems = 0, numOrders = 0, totalBill = 0;
    initMenuItems(menuItems);
    while (1) {
        printf("1. Add menu item\n2. Display menu\n3. Place an order\n4. View total bill\n5. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char name[50];
                int price;
                printf("Enter menu item name: ");
                scanf("%s", name);
                printf("Enter menu item price: ");
                scanf("%d", &price);
                addMenuItem(menuItems, numItems, name, price);
                numItems++;
                break;
            case 2:
                displayMenu(menuItems, numItems);
                break;
            case 3:
                printf("Enter number of orders: ");
                scanf("%d", &numOrders);
                int j;
                for (j = 0; j < numOrders; j++) {
                    takeOrder(menuItems, numItems);
                }
                numOrders = 0;
                break;
            case 4:
                totalBill = calculateBill(menuItems, numItems, numOrders);
                printf("Total bill: $%d\n", totalBill);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}