//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50

struct MenuItem {
    char name[50];
    float price;
};

struct Order {
    char itemName[50];
    int quantity;
};

void displayMenu(struct MenuItem menu[], int size) {
    printf("Cafe Menu:\n");
    for(int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("\n");
}

float calculateBill(struct Order orders[], int orderCount, struct MenuItem menu[], int menuSize) {
    float totalBill = 0.0;

    for(int i = 0; i < orderCount; i++) {
        for(int j = 0; j < menuSize; j++) {
            if(strcmp(orders[i].itemName, menu[j].name) == 0) {
                totalBill += (menu[j].price * orders[i].quantity);
            }
        }
    }

    return totalBill;
}

int main() {
    struct MenuItem menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 1.75},
        {"Sandwich", 5.00},
        {"Pasta", 7.50},
        {"Salad", 4.25},
        {"Burger", 6.00},
        {"Juice", 3.00},
        {"Cake", 2.00}
    };

    int menuSize = 8;
    struct Order orders[MAX_ITEMS];
    int orderCount = 0;

    int choice;
    char moreOrders;
    
    while (1) {
        displayMenu(menu, menuSize);

        printf("Enter the item name to order (or type 'exit' to finish): ");
        char itemName[50];
        scanf(" %[^\n]s", itemName);

        if (strcmp(itemName, "exit") == 0) {
            break;
        }

        printf("Enter quantity: ");
        int quantity;
        scanf("%d", &quantity);

        strcpy(orders[orderCount].itemName, itemName);
        orders[orderCount].quantity = quantity;
        orderCount++;
        
        printf("Would you like to order more items? (Y/N): ");
        scanf(" %c", &moreOrders);
        if (moreOrders == 'N' || moreOrders == 'n') {
            break;
        }
    }

    float totalBill = calculateBill(orders, orderCount, menu, menuSize);
    printf("\nYour total bill is: $%.2f\n", totalBill);

    return 0;
}