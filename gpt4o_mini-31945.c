//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 10
#define MAX_ITEMS 5
#define MAX_NAME_LENGTH 50
#define MAX_ITEM_LENGTH 30

typedef struct {
    char name[MAX_ITEM_LENGTH];
    float price;
} Item;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    int itemCount;
    Item orderedItems[MAX_ITEMS];
    float totalAmount;
} CustomerOrder;

void displayMenu(Item menu[], int itemCount);
void takeOrder(CustomerOrder *order, Item menu[], int itemCount);

int main() {
    Item menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 1.75},
        {"Sandwich", 5.00},
        {"Pastry", 3.00},
        {"Juice", 2.25}
    };
    
    CustomerOrder orders[MAX_CUSTOMERS];
    int customerCount = 0, i;

    printf("Welcome to the Cafe Billing System!\n");

    while (customerCount < MAX_CUSTOMERS) {
        printf("\n--- Customer %d ---\n", customerCount + 1);
        printf("Enter customer name: ");
        fgets(orders[customerCount].customerName, MAX_NAME_LENGTH, stdin);
        orders[customerCount].customerName[strcspn(orders[customerCount].customerName, "\n")] = 0; // Remove newline

        takeOrder(&orders[customerCount], menu, MAX_ITEMS);
        customerCount++;

        char moreOrders;
        printf("Do you want to add more customers? (y/n): ");
        scanf(" %c", &moreOrders);
        getchar(); // Clear newline from the input buffer
        if (moreOrders == 'n' || moreOrders == 'N') {
            break;
        }
    }

    float grandTotal = 0.0;
    printf("\n--- Final Bill ---\n");
    for (i = 0; i < customerCount; i++) {
        printf("\nCustomer Name: %s\n", orders[i].customerName);
        for (int j = 0; j < orders[i].itemCount; j++) {
            printf("Item: %s, Price: $%.2f\n", orders[i].orderedItems[j].name, orders[i].orderedItems[j].price);
        }
        printf("Total Amount: $%.2f\n", orders[i].totalAmount);
        grandTotal += orders[i].totalAmount;
    }
    printf("\nGrand Total for all customers: $%.2f\n", grandTotal);

    return 0;
}

void displayMenu(Item menu[], int itemCount) {
    printf("\n--- Menu ---\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void takeOrder(CustomerOrder *order, Item menu[], int itemCount) {
    order->itemCount = 0;
    order->totalAmount = 0.0;

    displayMenu(menu, itemCount);
    int itemNumber;
    while (order->itemCount < MAX_ITEMS) {
        printf("Select an item by number (0 to finish ordering): ");
        scanf("%d", &itemNumber);
        getchar(); // Clear newline from the input buffer

        if (itemNumber == 0) {
            break;
        } else if (itemNumber > 0 && itemNumber <= itemCount) {
            order->orderedItems[order->itemCount] = menu[itemNumber - 1];
            order->totalAmount += menu[itemNumber - 1].price;
            order->itemCount++;
            printf("Added %s to the order.\n", menu[itemNumber - 1].name);
        } else {
            printf("Invalid item number. Please try again.\n");
        }
    }
}