//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: brave
#include <stdio.h>

#define MAX_ITEMS 100

// Structure to hold menu item details
typedef struct {
    int id;
    char name[50];
    float price;
} MenuItem;

// Function to display the menu
void displayMenu(MenuItem menu[], int size) {
    printf("\n--- Cafe Menu ---\n");
    printf("ID\tItem\t\tPrice\n");
    for (int i = 0; i < size; i++) {
        printf("%d\t%s\t\t%.2f\n", menu[i].id, menu[i].name, menu[i].price);
    }
    printf("--------------------\n");
}

// Function to calculate total bill
float calculateTotal(int orderedItems[], int quantities[], MenuItem menu[], int size, int totalOrders) {
    float total = 0.0;
    for (int i = 0; i < totalOrders; i++) {
        int itemId = orderedItems[i];
        int quantity = quantities[i];
        total += menu[itemId].price * quantity;
    }
    return total;
}

// Main function
int main() {
    // Initializing menu items
    MenuItem menu[] = {
        {0, "Coffee", 2.50},
        {1, "Tea", 1.75},
        {2, "Sandwich", 3.00},
        {3, "Cake", 2.25},
        {4, "Juice", 2.00},
    };
    int numOfMenuItems = sizeof(menu) / sizeof(menu[0]);
    
    int orderedItems[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int totalOrders = 0;

    // Display the menu
    displayMenu(menu, numOfMenuItems);

    char continueOrdering = 'y';

    while (continueOrdering == 'y' && totalOrders < MAX_ITEMS) {
        int itemId, quantity;

        // Get user input for ordering
        printf("Enter item ID to order: ");
        scanf("%d", &itemId);
        if (itemId < 0 || itemId >= numOfMenuItems) {
            printf("Invalid item ID!\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &quantity);
        if (quantity <= 0) {
            printf("Invalid quantity!\n");
            continue;
        }

        orderedItems[totalOrders] = itemId;
        quantities[totalOrders] = quantity;
        totalOrders++;

        // Ask if the user wants to order more items
        printf("Do you want to order another item? (y/n): ");
        scanf(" %c", &continueOrdering);
    }

    // Calculate and display total bill
    float totalBill = calculateTotal(orderedItems, quantities, menu, numOfMenuItems, totalOrders);
    printf("\n--- Your Bill ---\n");
    for (int i = 0; i < totalOrders; i++) {
        printf("%s x%d\t\t%.2f\n", menu[orderedItems[i]].name, quantities[i], menu[orderedItems[i]].price * quantities[i]);
    }
    printf("--------------------\n");
    printf("Total amount to be paid: %.2f\n", totalBill);
    
    return 0;
}