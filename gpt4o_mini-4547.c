//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

void displayMenu(MenuItem menu[], int size) {
    printf("\n----- Welcome to Our Cafe -----\n");
    printf("No\tItem\t\tPrice\n");
    for (int i = 0; i < size; i++) {
        printf("%d\t%s\t\t%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("--------------------------------\n");
}

void calculateBill(MenuItem menu[], int size) {
    char choice[MAX_NAME_LENGTH];
    float totalAmount = 0;
    int itemCount = 0;

    printf("Please enter the name of the items you want to order (type 'done' to finish):\n");
    
    while (1) {
        printf("Item: ");
        scanf(" %[^\n]", choice);

        if (strcmp(choice, "done") == 0) {
            break;
        }

        int found = 0;
        for (int i = 0; i < size; i++) {
            if (strcmp(menu[i].name, choice) == 0) {
                int quantity;
                printf("Enter quantity for %s: ", menu[i].name);
                scanf("%d", &quantity);
                menu[i].quantity = quantity;
                totalAmount += menu[i].price * quantity;
                itemCount += quantity;
                found = 1;
                printf("Added %d x %s to the bill.\n", quantity, menu[i].name);
                break;
            }
        }

        if (!found) {
            printf("We're sorry, but we do not have %s on the menu.\n", choice);
        }
    }

    printf("\n----- Your Bill -----\n");
    printf("No\tItem\t\tQuantity\tTotal Price\n");
    for (int i = 0; i < size; i++) {
        if (menu[i].quantity > 0) {
            printf("%d\t%s\t\t%d\t\t%.2f\n", i + 1, menu[i].name, menu[i].quantity, menu[i].price * menu[i].quantity);
        }
    }
    printf("------------------------------------\n");
    printf("Total Amount: %.2f\n", totalAmount);
    printf("Thank you for visiting our cafe! We hope to see you again soon.\n");
}

int main() {
    MenuItem menu[MAX_ITEMS] = {
        {"Coffee", 2.50, 0},
        {"Tea", 1.75, 0},
        {"Sandwich", 5.00, 0},
        {"Pasta", 7.50, 0},
        {"Salad", 4.25, 0},
        {"Juice", 3.00, 0},
        {"Smoothie", 4.50, 0},
        {"Cake", 2.00, 0},
        {"Cookies", 1.50, 0},
        {"Water", 0.50, 0}
    };

    displayMenu(menu, MAX_ITEMS);
    calculateBill(menu, MAX_ITEMS);

    return 0;
}