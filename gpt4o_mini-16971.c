//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

// Structure to hold item details
typedef struct {
    char name[30];
    float price;
} Item;

// Function prototypes
void displayMenu(Item items[], int itemCount);
void takeOrder(Item items[], int itemCount, int order[], int *orderCount);
float calculateTotal(Item items[], int order[], int orderCount);
void printBill(Item items[], int order[], int orderCount, float total);

int main() {
    // Initialize the menu items
    Item menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 1.75},
        {"Sandwich", 5.00},
        {"Pasta", 6.50},
        {"Burger", 4.00},
        {"Cake", 3.00},
        {"Juice", 2.00},
        {"Soda", 1.50},
        {"Ice Cream", 2.25},
        {"Pizza", 8.00}
    };

    int order[MAX_ITEMS] = {0}; // Array to hold the order
    int orderCount = 0;          // Count of items in the order
    char nextOrder = 'y';        // Variable to control ordering process

    printf("Welcome to the Cafe Billing System!\n");

    // Main ordering loop
    while (nextOrder == 'y' || nextOrder == 'Y') {
        displayMenu(menu, MAX_ITEMS);
        takeOrder(menu, MAX_ITEMS, order, &orderCount);

        printf("Do you want to add more items to your order? (y/n): ");
        scanf(" %c", &nextOrder);
    }

    float total = calculateTotal(menu, order, orderCount);
    printBill(menu, order, orderCount, total);

    return 0;
}

// Function to display the menu
void displayMenu(Item items[], int itemCount) {
    printf("\nMenu:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, items[i].name, items[i].price);
    }
}

// Function to take the order from the user
void takeOrder(Item items[], int itemCount, int order[], int *orderCount) {
    int choice;
    printf("Select item by number (1-%d): ", itemCount);
    scanf("%d", &choice);

    if (choice < 1 || choice > itemCount) {
        printf("Invalid choice, please try again.\n");
        return;
    }

    order[*orderCount] = choice - 1; // Store the index of the selected item
    (*orderCount)++; // Increment the order count
    printf("Added %s to your order.\n", items[choice - 1].name);
}

// Function to calculate the total bill
float calculateTotal(Item items[], int order[], int orderCount) {
    float total = 0.0;
    for (int i = 0; i < orderCount; i++) {
        total += items[order[i]].price; // Add the price of each ordered item
    }
    return total;
}

// Function to print the bill
void printBill(Item items[], int order[], int orderCount, float total) {
    printf("\nYour Bill:\n");
    for (int i = 0; i < orderCount; i++) {
        printf("%s - $%.2f\n", items[order[i]].name, items[order[i]].price);
    }
    printf("Total: $%.2f\n", total);
    printf("Thank you for visiting!\n");
}