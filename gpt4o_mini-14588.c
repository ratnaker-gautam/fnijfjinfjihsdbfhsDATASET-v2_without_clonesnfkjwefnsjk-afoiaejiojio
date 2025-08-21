//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 50
#define MAX_ORDERS 100
#define ORDER_ID_LENGTH 10

typedef struct {
    char name[ITEM_NAME_LENGTH];
    double price;
    int quantity;
} MenuItem;

typedef struct {
    char orderID[ORDER_ID_LENGTH];
    MenuItem items[MAX_ITEMS];
    int itemCount;
    double totalAmount;
} Order;

void addItemToMenu(MenuItem *menu, int *menuCount);
void displayMenu(MenuItem *menu, int menuCount);
void createOrder(Order *order, MenuItem *menu, int menuCount);
void displayOrder(Order order);

int main() {
    MenuItem menu[MAX_ITEMS];
    Order orders[MAX_ORDERS];
    int menuCount = 0;
    int orderCount = 0;
    int choice;

    // Sample Menu Items
    strncpy(menu[menuCount].name, "Coffee", ITEM_NAME_LENGTH);
    menu[menuCount++].price = 2.50;
    
    strncpy(menu[menuCount].name, "Tea", ITEM_NAME_LENGTH);
    menu[menuCount++].price = 1.75;
    
    strncpy(menu[menuCount].name, "Sandwich", ITEM_NAME_LENGTH);
    menu[menuCount++].price = 5.00;

    do {
        printf("\nCafe Billing System Menu:\n");
        printf("1. Display Menu\n");
        printf("2. Create Order\n");
        printf("3. Display Orders\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMenu(menu, menuCount);
                break;
            case 2:
                createOrder(&orders[orderCount], menu, menuCount);
                orderCount++;
                break;
            case 3:
                for (int i = 0; i < orderCount; i++) {
                    printf("\nOrder %d:\n", i + 1);
                    displayOrder(orders[i]);
                }
                break;
            case 4:
                printf("Exiting the program. Thank you!\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void addItemToMenu(MenuItem *menu, int *menuCount) {
    if (*menuCount >= MAX_ITEMS) {
        printf("Menu is full, cannot add more items.\n");
        return;
    }
    printf("Enter item name: ");
    scanf("%s", menu[*menuCount].name);
    printf("Enter item price: ");
    scanf("%lf", &menu[*menuCount].price);
    (*menuCount)++;
}

void displayMenu(MenuItem *menu, int menuCount) {
    printf("\nMENU:\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void createOrder(Order *order, MenuItem *menu, int menuCount) {
    printf("Enter Order ID: ");
    scanf("%s", order->orderID);
    order->itemCount = 0;
    order->totalAmount = 0;

    int itemNumber, quantity;
    while (1) {
        displayMenu(menu, menuCount);
        printf("Select item number (0 to finish): ");
        scanf("%d", &itemNumber);
        
        if (itemNumber == 0) break;

        if (itemNumber < 1 || itemNumber > menuCount) {
            printf("Invalid item number, try again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu[itemNumber - 1].name);
        scanf("%d", &quantity);

        if (quantity < 1) {
            printf("Invalid quantity, try again.\n");
            continue;
        }

        order->items[order->itemCount] = menu[itemNumber - 1];
        order->items[order->itemCount].quantity = quantity;
        order->totalAmount += order->items[order->itemCount].price * quantity;
        order->itemCount++;
    }
    printf("Order created with ID: %s\n", order->orderID);
}

void displayOrder(Order order) {
    printf("Order ID: %s\n", order.orderID);
    for (int i = 0; i < order.itemCount; i++) {
        printf("%s (x%d) - $%.2f\n", order.items[i].name, order.items[i].quantity,
               order.items[i].price * order.items[i].quantity);
    }
    printf("Total Amount: $%.2f\n", order.totalAmount);
}