//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

// Define the structure for a menu item
typedef struct {
    char name[50];
    char description[100];
    double price;
} MenuItem;

// Function to initialize the menu items
void initMenuItems() {
    MenuItem menuItems[MAX_ITEMS];
    int i;

    strcpy(menuItems[0].name, "Coffee");
    strcpy(menuItems[0].description, "A hot cup of freshly brewed coffee.");
    menuItems[0].price = 2.50;

    strcpy(menuItems[1].name, "Tea");
    strcpy(menuItems[1].description, "A soothing cup of tea.");
    menuItems[1].price = 1.50;

    strcpy(menuItems[2].name, "Cake");
    strcpy(menuItems[2].description, "A delicious slice of cake.");
    menuItems[2].price = 3.50;

    // Add more menu items here...

    for (i = 0; i < MAX_ITEMS; i++) {
        printf("Item %d: %s - $%.2f\n", i+1, menuItems[i].name, menuItems[i].price);
    }
}

// Function to display the menu and take customer order
void orderMenu() {
    MenuItem menuItems[MAX_ITEMS];
    int i, choice;
    char order[100];

    // Initialize the menu items
    initMenuItems();

    // Display the menu
    printf("\nWelcome to the Cafe! Here's our menu:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s\n", i+1, menuItems[i].name);
    }

    printf("\nEnter your order (e.g. 1 Coffee, 2 Tea): ");
    scanf("%s", order);

    // Parse the customer order
    choice = atoi(order) - 1;
    if (choice >= 0 && choice < MAX_ITEMS) {
        printf("\nYou ordered: %s\n", menuItems[choice].name);
    } else {
        printf("\nInvalid order.\n");
    }
}

// Function to calculate the total cost of the order
double calculateTotal(MenuItem menuItems[], int numItems) {
    double total = 0.0;
    int i;

    for (i = 0; i < numItems; i++) {
        total += menuItems[i].price;
    }

    return total;
}

// Function to print the receipt
void printReceipt(double total) {
    printf("\nYour order total is: $%.2f\n", total);
}

int main() {
    orderMenu();
    return 0;
}