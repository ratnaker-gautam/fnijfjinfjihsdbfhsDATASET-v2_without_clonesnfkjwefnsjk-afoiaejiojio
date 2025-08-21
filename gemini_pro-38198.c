//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Structure to store the menu items and their prices
struct MenuItem {
    char name[50];
    float price;
};

// Function to display the menu
void displayMenu(struct MenuItem menu[], int size) {
    printf("Menu:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - %.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

// Function to get the user's order
void getOrder(struct MenuItem menu[], int size, int *order, int *quantity) {
    int choice;
    int qty;

    printf("Enter your order (enter 0 to finish):\n");
    while (1) {
        printf("Enter the item number: ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > size) {
            printf("Invalid item number. Please enter a valid number (1-%d): ", size);
        } else {
            printf("Enter the quantity: ");
            scanf("%d", &qty);

            order[choice - 1] = choice;
            quantity[choice - 1] = qty;
        }
    }
}

// Function to calculate the total bill
float calculateBill(struct MenuItem menu[], int size, int order[], int quantity[]) {
    float total = 0.0;

    for (int i = 0; i < size; i++) {
        if (order[i] != 0) {
            total += menu[order[i] - 1].price * quantity[i];
        }
    }

    return total;
}

// Function to print the bill
void printBill(struct MenuItem menu[], int size, int order[], int quantity[], float total) {
    printf("\nBill:\n");
    for (int i = 0; i < size; i++) {
        if (order[i] != 0) {
            printf("%s x %d = %.2f\n", menu[order[i] - 1].name, quantity[i], menu[order[i] - 1].price * quantity[i]);
        }
    }

    printf("Total: %.2f\n", total);
}

// Main function
int main() {
    // Create the menu
    struct MenuItem menu[] = {
        {"Coffee", 2.50},
        {"Tea", 2.00},
        {"Cake", 3.50},
        {"Sandwich", 4.00},
        {"Salad", 4.50}
    };
    int size = sizeof(menu) / sizeof(menu[0]);

    // Get the user's order
    int order[size];
    int quantity[size];
    getOrder(menu, size, order, quantity);

    // Calculate the total bill
    float total = calculateBill(menu, size, order, quantity);

    // Print the bill
    printBill(menu, size, order, quantity, total);

    return 0;
}