//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    char name[MAX_NAME_LENGTH];
    MenuItem items[MAX_ITEMS];
    int itemCount;
    float totalBill;
} Order;

MenuItem menu[MAX_ITEMS];
int menuCount = 0;

void addMenuItem(const char *name, float price) {
    if (menuCount < MAX_ITEMS) {
        strcpy(menu[menuCount].name, name);
        menu[menuCount].price = price;
        menuCount++;
    } else {
        printf("Menu is full! Can't add more items.\n");
    }
}

void printMenu() {
    printf("----- Cafe Menu -----\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("----------------------\n");
}

void initializeMenu() {
    addMenuItem("Coffee", 2.50);
    addMenuItem("Tea", 1.80);
    addMenuItem("Sandwich", 3.50);
    addMenuItem("Cake", 4.00);
    addMenuItem("Juice", 2.00);
}

void takeOrder(Order *order) {
    printf("Enter your name: ");
    fgets(order->name, MAX_NAME_LENGTH, stdin);
    order->name[strcspn(order->name, "\n")] = 0; // Remove newline character
    order->itemCount = 0;
    order->totalBill = 0;

    int choice;
    while (1) {
        printMenu();
        printf("Enter the item number to order (0 to finish): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= menuCount) {
            order->items[order->itemCount] = menu[choice - 1];
            order->totalBill += menu[choice - 1].price;
            order->itemCount++;
            printf("Added %s to your order. Total so far: $%.2f\n", menu[choice - 1].name, order->totalBill);
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }
}

void printBill(const Order *order) {
    printf("\n----- Bill for %s -----\n", order->name);
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
    printf("-----------------------------\n");
    printf("Total: $%.2f\n", order->totalBill);
    printf("-----------------------------\n");
}

int main() {
    initializeMenu();
    
    int orderCount = 0;
    Order orders[MAX_ITEMS];

    while (1) {
        Order currentOrder;
        takeOrder(&currentOrder);
        
        if (currentOrder.itemCount > 0) {
            orders[orderCount++] = currentOrder;
            printBill(&currentOrder);
        }

        char moreOrders;
        printf("Would you like to take another order? (y/n): ");
        getchar(); // clear newline character left by scanf
        moreOrders = getchar();
        if (moreOrders != 'y' && moreOrders != 'Y') {
            break;
        }
    }

    printf("Thank you for using the Cafe Billing System!\n");
    return 0;
}