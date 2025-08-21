//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ORDER 50

// Structure to hold menu item details
typedef struct {
    char name[30];
    float price;
} MenuItem;

// Structure to hold order details
typedef struct {
    MenuItem item;
    int quantity;
} Order;

// Function prototypes
void displayMenu(MenuItem menu[], int size);
void takeOrder(Order orders[], int *orderCount, MenuItem menu[], int menuSize);
float calculateTotal(Order orders[], int orderCount);
void printReceipt(Order orders[], int orderCount, float total);

int main() {
    MenuItem menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 2.00},
        {"Sandwich", 5.00},
        {"Burger", 6.00},
        {"Pasta", 7.00},
        {"Cake", 3.50},
        {"Juice", 2.50},
        {"Water", 1.00},
        {"Ice Cream", 4.00},
        {"Soda", 1.50}
    };

    Order orders[MAX_ORDER];
    int orderCount = 0;
    char choice;

    printf("Welcome to the Cafe Billing System!\n");

    do {
        displayMenu(menu, MAX_ITEMS);
        takeOrder(orders, &orderCount, menu, MAX_ITEMS);
        
        printf("Do you want to take more orders? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    float total = calculateTotal(orders, orderCount);
    printReceipt(orders, orderCount, total);
    
    return 0;
}

// Function to display the menu
void displayMenu(MenuItem menu[], int size) {
    printf("\n-------- Cafe Menu --------\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("---------------------------\n");
}

// Function to take orders from the user
void takeOrder(Order orders[], int *orderCount, MenuItem menu[], int menuSize) {
    int itemNumber, quantity;

    printf("Enter the item number to order (1 to %d): ", menuSize);
    scanf("%d", &itemNumber);

    if (itemNumber < 1 || itemNumber > menuSize) {
        printf("Invalid item number!\n");
        return;
    }

    printf("Enter quantity of %s: ", menu[itemNumber - 1].name);
    scanf("%d", &quantity);

    if (*orderCount < MAX_ORDER) {
        orders[*orderCount].item = menu[itemNumber - 1];
        orders[*orderCount].quantity = quantity;
        (*orderCount)++;
    } else {
        printf("Order limit reached.\n");
    }
}

// Function to calculate the total cost of the order
float calculateTotal(Order orders[], int orderCount) {
    float total = 0.0;
    for (int i = 0; i < orderCount; i++) {
        total += orders[i].item.price * orders[i].quantity;
    }
    return total;
}

// Function to print the receipt
void printReceipt(Order orders[], int orderCount, float total) {
    printf("\n-------- Receipt --------\n");
    for (int i = 0; i < orderCount; i++) {
        printf("%s - %d x $%.2f = $%.2f\n", orders[i].item.name, 
               orders[i].quantity, orders[i].item.price, 
               orders[i].item.price * orders[i].quantity);
    }
    printf("------------------------\n");
    printf("Total Amount: $%.2f\n", total);
    printf("Thank you for visiting!\n");
}