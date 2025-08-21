//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Function to print the menu
void printMenu() {
    printf("Welcome to Cafe Billing System\n");
    printf("1. Order\n");
    printf("2. Bill\n");
    printf("3. Exit\n");
}

// Function to take order
void order() {
    int choice;
    printf("Enter your choice:\n");
    scanf("%d", &choice);
    printf("You ordered %d\n", choice);
}

// Function to calculate the bill
int bill(int numOrders, int *orders) {
    int total = 0;
    for (int i = 0; i < numOrders; i++) {
        total += orders[i];
    }
    return total;
}

// Main function
int main() {
    int numOrders, choice;
    int *orders;

    // Dynamically allocate memory for orders
    orders = (int *) malloc(sizeof(int));

    // Take number of orders as input
    printf("Enter number of orders:\n");
    scanf("%d", &numOrders);

    // Take orders
    for (int i = 0; i < numOrders; i++) {
        orders = (int *) realloc(orders, sizeof(int) * (i + 1));
        printf("Enter order %d:\n", i + 1);
        scanf("%d", &orders[i]);
    }

    // Print menu
    while (1) {
        printMenu();
        printf("Enter your choice:\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Order
                order();
                break;
            case 2:
                // Bill
                int billAmount = bill(numOrders, orders);
                printf("Your bill amount is %d\n", billAmount);
                break;
            case 3:
                // Exit
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}