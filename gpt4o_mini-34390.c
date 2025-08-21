//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_CUSTOMERS 10
#define DISCOUNT_RATE 0.1

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    MenuItem items[MAX_ITEMS];
    int itemCount;
} CustomerOrder;

MenuItem menu[MAX_ITEMS];
int menuItemCount = 0;

void initializeMenu() {
    strcpy(menu[menuItemCount].name, "Neon Noodles");
    menu[menuItemCount++].price = 5.00;
    
    strcpy(menu[menuItemCount].name, "Cyber Sushi");
    menu[menuItemCount++].price = 8.50;

    strcpy(menu[menuItemCount].name, "Holo-Burgers");
    menu[menuItemCount++].price = 6.75;

    strcpy(menu[menuItemCount].name, "Matrix Coffee");
    menu[menuItemCount++].price = 2.50;

    strcpy(menu[menuItemCount].name, "Synth-Tea");
    menu[menuItemCount++].price = 3.00;
}

void printMenu() {
    printf("\n----- Welcome to the Cyber Cafe -----\n");
    printf("Available Menu Items:\n");
    for (int i = 0; i < menuItemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("--------------------------------------\n");
}

void takeOrder(CustomerOrder *order) {
    printf("Enter your name: ");
    scanf(" %[^\n]%*c", order->customerName);
    order->itemCount = 0;

    int choice;
    do {
        printf("Select item by number (1-%d) or 0 to finish: ", menuItemCount);
        scanf("%d", &choice);
        if (choice > 0 && choice <= menuItemCount) {
            order->items[order->itemCount++] = menu[choice - 1];
            printf("Added %s to order.\n", menu[choice - 1].name);
        }
    } while(choice != 0 && order->itemCount < MAX_ITEMS);
}

float calculateTotal(CustomerOrder *order) {
    float total = 0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->items[i].price;
    }
    return total;
}

void printReceipt(CustomerOrder *order, float total) {
    printf("\n----- Receipt for %s -----\n", order->customerName);
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
    if (order->itemCount > 3) {
        float discount = total * DISCOUNT_RATE;
        total -= discount;
        printf("Discount: -$%.2f (On orders of 4 or more items)\n", discount);
    }
    printf("Total: $%.2f\n", total);
    printf("-------------------------------------\n");
}

int main() {
    initializeMenu();

    CustomerOrder orders[MAX_CUSTOMERS];
    int orderCount = 0;

    while (orderCount < MAX_CUSTOMERS) {
        printMenu();
        takeOrder(&orders[orderCount]);

        float total = calculateTotal(&orders[orderCount]);
        printReceipt(&orders[orderCount], total);

        orderCount++;

        char continueOrdering;
        printf("Would you like to take another order? (y/n): ");
        scanf(" %c", &continueOrdering);
        if (continueOrdering != 'y') {
            break;
        }
    }

    printf("\nThank you for visiting the Cyber Cafe! Stay neon and safe!\n");
    return 0;
}