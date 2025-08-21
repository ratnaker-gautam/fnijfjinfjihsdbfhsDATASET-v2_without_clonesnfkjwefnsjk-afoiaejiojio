//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the menu items and their prices
char menu[10][20] = {"Coffee", "Tea", "Soda", "Juice", "Water", "Sandwich", "Cake", "Cookie", "Muffin", "Fruit"};
double prices[10] = {1.50, 1.25, 1.00, 1.25, 0.50, 5.00, 2.50, 1.00, 1.25, 1.00};

// Generate a random order
int generateOrder() {
    srand(time(NULL));
    return rand() % 10;
}

// Calculate the total cost of the order
double calculateTotal(int order[], int size) {
    double total = 0.0;
    for (int i = 0; i < size; i++) {
        total += prices[order[i]];
    }
    return total;
}

// Print the receipt
void printReceipt(int order[], int size, double total) {
    printf("===================================================\n");
    printf("Cafe Billing System\n");
    printf("===================================================\n");
    printf("Items Ordered:\n");

    for (int i = 0; i < size; i++) {
        printf("%s: $%.2f\n", menu[order[i]], prices[order[i]]);
    }

    printf("---------------------------------------------------\n");
    printf("Total: $%.2f\n", total);
    printf("===================================================\n");
    printf("Thank you for your patronage!\n");
}

int main() {
    // Generate a random order
    int order[10];
    for (int i = 0; i < 10; i++) {
        order[i] = generateOrder();
    }

    // Calculate the total cost of the order
    double total = calculateTotal(order, 10);

    // Print the receipt
    printReceipt(order, 10, total);

    return 0;
}