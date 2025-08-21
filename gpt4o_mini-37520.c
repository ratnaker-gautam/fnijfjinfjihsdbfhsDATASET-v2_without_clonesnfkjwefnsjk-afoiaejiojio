//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct MenuItem {
    char name[50];
    float price;
};

struct OrderItem {
    char name[50];
    int quantity;
};

void displayMenu(struct MenuItem menu[], int count) {
    printf("Welcome to the C Cafe! Here is our menu:\n");
    printf("----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("----------------------------------------\n");
}

void processOrder(struct MenuItem menu[], int menuCount, struct OrderItem order[], int *orderCount) {
    int choice, quantity;

    printf("Please enter the item number (0 to finish): ");
    while (1) {
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > menuCount) {
            printf("Invalid choice! Please try again: ");
            continue;
        }

        printf("Enter quantity for %s: ", menu[choice - 1].name);
        scanf("%d", &quantity);

        strcpy(order[*orderCount].name, menu[choice - 1].name);
        order[*orderCount].quantity = quantity;
        (*orderCount)++;
        
        printf("Added %d x %s to your order!\n", quantity, menu[choice - 1].name);
        printf("Enter the next item number (0 to finish): ");
    }
}

void displayReceipt(struct OrderItem order[], int orderCount, struct MenuItem menu[], int menuCount) {
    printf("\n************ Your Receipt ************\n");
    float total = 0.0;
    
    for (int i = 0; i < orderCount; i++) {
        for (int j = 0; j < menuCount; j++) {
            if (strcmp(order[i].name, menu[j].name) == 0) {
                float itemTotal = menu[j].price * order[i].quantity;
                printf("%s x %d = $%.2f\n", order[i].name, order[i].quantity, itemTotal);
                total += itemTotal;
            }
        }
    }
    
    printf("----------------------------------------\n");
    printf("Total Amount Due: $%.2f\n", total);
    printf("Thank you for visiting C Cafe!\n");
    printf("***************************************\n");
}

int main() {
    struct MenuItem menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 2.00},
        {"Sandwich", 5.00},
        {"Salad", 4.50},
        {"Pastry", 3.00},
        {"Juice", 2.70}
    };
    int menuCount = 6;
    
    struct OrderItem order[MAX_ITEMS];
    int orderCount = 0;

    displayMenu(menu, menuCount);
    processOrder(menu, menuCount, order, &orderCount);
    displayReceipt(order, orderCount, menu, menuCount);

    return 0;
}