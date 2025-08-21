//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    char name[50];
    int quantity;
    float totalCost;
} OrderItem;

void displayMenu(MenuItem menu[], int itemCount) {
    printf("Welcome to the Cheery Cafe!\n");
    printf("Here is our delightful menu:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("Please enter the number of items you wish to order (up to %d):\n", MAX_ITEMS);
}

void processOrder(MenuItem menu[], OrderItem order[], int *orderCount) {
    int itemNumber;
    printf("Enter the item number you want to order (0 to finish): ");
    while (1) {
        scanf("%d", &itemNumber);
        if (itemNumber == 0) {
            break; // Finish ordering
        } else if (itemNumber < 1 || itemNumber > MAX_ITEMS) {
            printf("Oops! Invalid item number. Try again: ");
            continue; // Invalid input
        }

        printf("How many of %s do you want? ", menu[itemNumber - 1].name);
        int quantity;
        scanf("%d", &quantity);

        // Adding to order
        strcpy(order[*orderCount].name, menu[itemNumber - 1].name);
        order[*orderCount].quantity = quantity;
        order[*orderCount].totalCost = menu[itemNumber - 1].price * quantity;
        (*orderCount)++;
        
        printf("Got it! You ordered %d of %s.\n", quantity, menu[itemNumber - 1].name);
        printf("Enter next item (or 0 to finish): ");
    }
}

void printBill(OrderItem order[], int orderCount) {
    printf("\n--- Your Cheery Cafe Bill ---\n");
    float totalBill = 0.0;
    for (int i = 0; i < orderCount; i++) {
        printf("%s x %d = $%.2f\n", order[i].name, order[i].quantity, order[i].totalCost);
        totalBill += order[i].totalCost;
    }
    printf("Total Amount Due: $%.2f\n", totalBill);
    printf("Thank you for visiting Cheery Cafe! Have a great day!\n");
}

int main() {
    MenuItem menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 2.00},
        {"Cake", 4.00},
        {"Sandwich", 5.50},
        {"Salad", 6.00},
        {"Juice", 3.00},
        {"Soda", 1.50},
        {"Pastry", 3.50},
        {"Cookies", 2.75},
        {"Ice Cream", 4.50}
    };

    OrderItem order[MAX_ITEMS];
    int orderCount = 0;

    displayMenu(menu, MAX_ITEMS);
    processOrder(menu, order, &orderCount);
    printBill(order, orderCount);
    
    return 0;
}