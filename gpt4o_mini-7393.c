//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct {
    char name[30];
    float price;
} MenuItem;

void displayMenu(MenuItem menu[], int size) {
    printf("\n---- Cafe Menu ----\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("-------------------\n");
}

float calculateTotal(int orders[], MenuItem menu[], int size) {
    float total = 0.0;
    for (int i = 0; i < size; i++) {
        if (orders[i] > 0) {
            total += orders[i] * menu[i].price;
        }
    }
    return total;
}

void processOrder(MenuItem menu[], int size) {
    int orders[MAX_ITEMS] = {0};
    char moreOrder;
    
    do {
        displayMenu(menu, size);
        
        int choice;
        printf("What would you like to order? (1-%d): ", size);
        scanf("%d", &choice);

        if (choice < 1 || choice > size) {
            printf("Hmm, that doesn't seem to be on the menu.\n");
            continue;
        }

        printf("How many %s would you like to order?\n", menu[choice - 1].name);
        scanf("%d", &orders[choice - 1]);

        printf("Would you like to order something else? (y/n): ");
        scanf(" %c", &moreOrder);
        
    } while (moreOrder == 'y' || moreOrder == 'Y');
    
    float total = calculateTotal(orders, menu, size);
    printf("\nYour total bill is: $%.2f\n", total);
}

int main() {
    MenuItem menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 2.00},
        {"Sandwich", 5.00},
        {"Cake", 3.50},
        {"Juice", 4.00},
        {"Smoothie", 5.50},
        {"Pasta", 7.00},
        {"Pizza", 8.00},
        {"Salad", 6.00},
        {"Ice Cream", 3.00}
    };

    char proceed;
    printf("Welcome to the Cafe Billing System!\n");
    
    do {
        processOrder(menu, MAX_ITEMS);
        printf("Would you like to start a new order? (y/n): ");
        scanf(" %c", &proceed);
    } while (proceed == 'y' || proceed == 'Y');

    printf("Thank you for visiting! Have a great day!\n");
    return 0;
}