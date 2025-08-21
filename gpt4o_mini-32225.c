//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 30

struct MenuItem {
    char name[MAX_NAME_LENGTH];
    float price;
};

// Function Prototypes
void showMenu(struct MenuItem menu[], int itemCount);
void takeOrder(struct MenuItem menu[], int itemCount);
void calculateBill(float *total, int order[], int itemCount, struct MenuItem menu[]);
void printReceipt(float total, int order[], int itemCount, struct MenuItem menu[]);

int main() {
    struct MenuItem menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 1.50},
        {"Sandwich", 5.00},
        {"Cake", 3.00},
        {"Juice", 2.00},
        {"Pasta", 7.00},
        {"Burger", 6.00},
        {"Pizza", 8.00},
        {"Salad", 4.00},
        {"Ice Cream", 3.50}
    };

    int itemCount = 10;
    char anotherOrder = 'y';

    printf("Welcome to Retro Cafe!\n");
    while (anotherOrder == 'y') {
        takeOrder(menu, itemCount);
        printf("\nWould you like to place another order? (y/n): ");
        scanf(" %c", &anotherOrder);
    }

    printf("\nThank you for visiting Retro Cafe! See you next time!\n");
    
    return 0;
}

void showMenu(struct MenuItem menu[], int itemCount) {
    printf("\n--- Retro Cafe Menu ---\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("-----------------------\n");
}

void takeOrder(struct MenuItem menu[], int itemCount) {
    showMenu(menu, itemCount);
    int order[MAX_ITEMS] = {0};
    int choice;
    float total = 0.0;
    int count = 0;

    while (1) {
        printf("Enter the item number to order (0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > itemCount) {
            printf("Invalid choice. Please try again.\n");
            continue;
        } else {
            order[count++] = choice - 1;
            total += menu[choice - 1].price;
            printf("Added %s to your order.\n", menu[choice - 1].name);
        }
    }

    printReceipt(total, order, count, menu);
}

void printReceipt(float total, int order[], int itemCount, struct MenuItem menu[]) {
    printf("\n--- Receipt ---\n");
    for (int i = 0; i < itemCount; i++) {
        if (order[i] != 0) {
            printf("%s - $%.2f\n", menu[order[i]].name, menu[order[i]].price);
        }
    }
    printf("----------------\n");
    printf("Total: $%.2f\n", total);
    printf("Thank you for your order!\n");
}