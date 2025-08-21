//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU_ITEMS 100
#define MAX_CUSTOMERS 50

typedef struct {
    char name[50];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    char customerName[50];
    MenuItem orderedItems[MAX_MENU_ITEMS];
    int itemCount;
} Order;

MenuItem menu[MAX_MENU_ITEMS];
int menuCount = 0;

void addMenuItem(const char* name, float price) {
    strcpy(menu[menuCount].name, name);
    menu[menuCount].price = price;
    menu[menuCount].quantity = 0; // Initialize quantity to 0
    menuCount++;
}

void displayMenu() {
    printf("\n----- Cafe Menu -----\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("---------------------\n");
}

void takeOrder(Order* order) {
    char choice[10];
    order->itemCount = 0;

    printf("Enter your name: ");
    scanf("%s", order->customerName);

    while (1) {
        displayMenu();
        printf("Enter the item number to order (or 'done' to finish): ");
        scanf("%s", choice);

        if (strcmp(choice, "done") == 0) {
            break;
        }

        int itemNumber = atoi(choice) - 1;

        if (itemNumber < 0 || itemNumber >= menuCount) {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        order->orderedItems[order->itemCount] = menu[itemNumber];
        order->orderedItems[order->itemCount].quantity++;
        order->itemCount++;
        printf("You ordered: %s\n", menu[itemNumber].name);
    }
}

float calculateTotal(Order* order) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->orderedItems[i].price * order->orderedItems[i].quantity;
    }
    return total;
}

void printReceipt(Order* order) {
    printf("\n--- Receipt for %s ---\n", order->customerName);
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s x%d - $%.2f\n", order->orderedItems[i].name, order->orderedItems[i].quantity, order->orderedItems[i].price * order->orderedItems[i].quantity);
    }
    
    float total = calculateTotal(order);
    printf("Total: $%.2f\n", total);
    printf("------------------------\n");
}

int main() {
    // Setup cafe menu items
    addMenuItem("Coffee", 2.50);
    addMenuItem("Tea", 1.75);
    addMenuItem("Sandwich", 5.00);
    addMenuItem("Cake", 3.25);
    
    Order orders[MAX_CUSTOMERS];
    int orderCount = 0;

    while (1) {
        Order newOrder;
        takeOrder(&newOrder);

        if (newOrder.itemCount > 0) {
            orders[orderCount] = newOrder;
            orderCount++;

            printReceipt(&newOrder);
        }

        char continueChoice[10];
        printf("Would you like to take another order? (yes/no): ");
        scanf("%s", continueChoice);
        if (strcmp(continueChoice, "no") == 0) {
            break;
        }
    }

    printf("Thank you for visiting the Cafe!\n");
    return 0;
}