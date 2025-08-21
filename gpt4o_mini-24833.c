//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 50

// Structure to represent a menu item
typedef struct {
    char name[ITEM_NAME_LENGTH];
    float price;
} MenuItem;

// Structure to represent an order
typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Order;

// Function to create a menu
void createMenu(MenuItem menu[], int *menuLength) {
    strcpy(menu[0].name, "Canned Beans");
    menu[0].price = 2.50;
    
    strcpy(menu[1].name, "Dried Meat");
    menu[1].price = 5.00;

    strcpy(menu[2].name, "MRE Pack");
    menu[2].price = 15.00;

    strcpy(menu[3].name, "Water Bottle");
    menu[3].price = 1.00;

    strcpy(menu[4].name, "Ration Bar");
    menu[4].price = 2.00;

    *menuLength = 5;
}

// Function to display the menu
void displayMenu(MenuItem menu[], int menuLength) {
    printf("\n--- Apocalypse Cafe Menu ---\n");
    for (int i = 0; i < menuLength; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

// Function to take an order
void takeOrder(Order *order, MenuItem menu[], int menuLength) {
    int choice;
    char anotherOrder;

    order->itemCount = 0;

    do {
        printf("Choose an item number (1 to %d): ", menuLength);
        scanf("%d", &choice);

        if (choice < 1 || choice > menuLength) {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        order->items[order->itemCount] = menu[choice - 1];
        order->itemCount++;

        printf("Would you like to add another item (y/n)? ");
        scanf(" %c", &anotherOrder);

    } while (anotherOrder == 'y' && order->itemCount < MAX_ITEMS);
}

// Function to calculate the total amount
float calculateTotal(Order *order) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->items[i].price;
    }
    return total;
}

// Function to print the bill
void printBill(Order *order) {
    printf("\n--- Your Invoice ---\n");
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
    float total = calculateTotal(order);
    printf("Total: $%.2f\n", total);
    printf("-----------------------\n");
    printf("Thank you for surviving with us at the Apocalypse Cafe!\n");
}

int main() {
    MenuItem menu[MAX_ITEMS];
    Order order;
    int menuLength;

    createMenu(menu, &menuLength);
    displayMenu(menu, menuLength);
    takeOrder(&order, menu, menuLength);
    printBill(&order);

    return 0;
}