//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

void displayMenu(MenuItem menu[], int size) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("-------------------\n");
}

int getValidatedInput(int lower, int upper) {
    int choice;
    while (1) {
        printf("Enter your choice (%d-%d): ", lower, upper);
        if (scanf("%d", &choice) == 1 && choice >= lower && choice <= upper) {
            getchar(); // clear newline from the input buffer
            return choice;
        } else {
            printf("Invalid input. Please try again.\n");
            while(getchar() != '\n'); // clear the input buffer
        }
    }
}

float getValidatedQuantity() {
    float quantity;
    while (1) {
        printf("Enter the quantity: ");
        if (scanf("%f", &quantity) == 1 && quantity > 0) {
            getchar(); // clear newline from the input buffer
            return quantity;
        } else {
            printf("Invalid input. Please enter a positive number.\n");
            while(getchar() != '\n'); // clear the input buffer
        }
    }
}

void generateBill(MenuItem menu[], int orders[], float quantities[], int itemCount) {
    float total = 0.0;
    printf("\n--- Bill Summary ---\n");
    for (int i = 0; i < itemCount; i++) {
        if (orders[i] > 0) {
            float itemTotal = menu[orders[i]].price * quantities[i];
            printf("%s x %.2f = $%.2f\n", menu[orders[i]].name, quantities[i], itemTotal);
            total += itemTotal;
        }
    }
    printf("-------------------\nTotal Bill: $%.2f\n", total);
}

int main() {
    MenuItem menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 1.75},
        {"Sandwich", 5.00},
        {"Pastry", 3.50},
        {"Salad", 4.00},
        {"Juice", 2.25}
    };

    int orders[MAX_ITEMS] = {0};
    float quantities[MAX_ITEMS] = {0.0};
    int itemCount = sizeof(menu) / sizeof(menu[0]);
    
    while (1) {
        displayMenu(menu, itemCount);
        printf("Select an item (1-%d) or press 0 to finish: ", itemCount);
        int choice = getValidatedInput(0, itemCount);
        
        if (choice == 0) {
            break; // Exit loop if user chooses to finish
        }

        int itemIndex = choice - 1;
        orders[itemIndex] += 1; // Increment the number of orders for the selected item
        quantities[itemIndex] += getValidatedQuantity(); // Get quantity for the selected item

        char anotherOrder;
        printf("Would you like to order another item? (y/n): ");
        scanf(" %c", &anotherOrder);
        getchar(); // clear newline from the input buffer
        if (anotherOrder != 'y' && anotherOrder != 'Y') {
            break;
        }
    }
    
    generateBill(menu, orders, quantities, itemCount);
    return 0;
}