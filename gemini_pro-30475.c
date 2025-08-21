//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the menu items and their prices
char menu[10][50] = {
    "Coffee",
    "Tea",
    "Juice",
    "Sandwich",
    "Salad",
    "Soup",
    "Cake",
    "Pastry",
    "Cookie",
    "Muffin"
};
float prices[10] = {
    1.50,
    1.25,
    1.75,
    2.50,
    3.00,
    2.00,
    1.75,
    1.50,
    1.00,
    1.25
};

// Get the user's order
void getOrder(int *order, int *quantity) {
    int i, j;
    char input[50];

    // Print the menu
    printf("Menu:\n");
    for (i = 0; i < 10; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i], prices[i]);
    }

    // Get the user's order
    printf("Enter your order (item number and quantity, separated by a space): ");
    scanf("%s", input);

    // Parse the user's order
    char *token = strtok(input, " ");
    while (token != NULL) {
        i = atoi(token);
        token = strtok(NULL, " ");
        j = atoi(token);
        order[i - 1] = j;
        token = strtok(NULL, " ");
    }
}

// Calculate the total bill
float calculateBill(int *order, int *quantity) {
    int i;
    float total = 0.0;

    // Calculate the total bill
    for (i = 0; i < 10; i++) {
        total += order[i] * prices[i];
    }

    return total;
}

// Print the receipt
void printReceipt(int *order, int *quantity, float total) {
    int i;

    // Print the receipt
    printf("\nReceipt:\n");
    for (i = 0; i < 10; i++) {
        if (order[i] > 0) {
            printf("%d %s x $%.2f = $%.2f\n", quantity[i], menu[i], prices[i], order[i] * prices[i]);
        }
    }
    printf("Total: $%.2f\n", total);
}

// Main function
int main() {
    int order[10] = {0};
    int quantity[10] = {0};
    float total;

    // Get the user's order
    getOrder(order, quantity);

    // Calculate the total bill
    total = calculateBill(order, quantity);

    // Print the receipt
    printReceipt(order, quantity, total);

    return 0;
}