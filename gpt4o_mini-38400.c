//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct {
    char name[50];
    float price;
} MenuItem;

MenuItem menu[MAX_ITEMS] = {
    {"Coffee", 2.5},
    {"Tea", 1.5},
    {"Sandwich", 3.0},
    {"Burger", 4.5},
    {"Fries", 2.0},
    {"Soda", 1.0},
    {"Cake", 3.5},
    {"Pasta", 5.0},
    {"Pizza", 6.0},
    {"Ice Cream", 2.5}
};

void displayMenu() {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("%d. Finish Order\n", MAX_ITEMS + 1);
}

float takeOrder() {
    int choice;
    printf("\nPlease choose an item (1 to %d): ", MAX_ITEMS + 1);
    scanf("%d", &choice);

    if (choice >= 1 && choice <= MAX_ITEMS) {
        printf("You ordered: %s for $%.2f\n", menu[choice - 1].name, menu[choice - 1].price);
        return menu[choice - 1].price + takeOrder();  // Recursion for the next order
    } else if (choice == MAX_ITEMS + 1) {
        return 0.0; // End ordering
    } else {
        printf("Invalid choice! Please try again.\n");
        return takeOrder(); // Handle invalid option
    }
}

void printBill(float total) {
    printf("\n--- Your Total Bill ---\n");
    printf("Total Amount: $%.2f\n", total);
    printf("Thank you for visiting our cafe!\n");
}

int main() {
    printf("Welcome to the Cafe Billing System\n");
    float total = 0.0;
    displayMenu();
    total = takeOrder();
    printBill(total);
    return 0;
}