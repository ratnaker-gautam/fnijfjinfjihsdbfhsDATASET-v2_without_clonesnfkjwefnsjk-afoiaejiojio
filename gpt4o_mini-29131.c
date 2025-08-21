//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_ORDERS 100

typedef struct {
    char name[30];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Menu;

typedef struct {
    char customerName[30];
    MenuItem orderedItems[MAX_ITEMS];
    int orderCount;
    float total;
} Order;

void displayMenu(Menu *menu) {
    printf("***** Cafe Menu *****\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("************************\n");
}

void addItemToMenu(Menu *menu, char *name, float price) {
    strcpy(menu->items[menu->itemCount].name, name);
    menu->items[menu->itemCount].price = price;
    menu->itemCount++;
}

void createOrder(Order *order, Menu *menu) {
    printf("Enter customer name: ");
    scanf("%s", order->customerName);
    order->orderCount = 0;
    order->total = 0.0;

    int choice;
    do {
        displayMenu(menu);
        printf("Select an item to order (or 0 to finish): ");
        scanf("%d", &choice);

        if (choice > 0 && choice <= menu->itemCount) {
            order->orderedItems[order->orderCount] = menu->items[choice - 1];
            order->total += menu->items[choice - 1].price;
            order->orderCount++;
            printf("Added %s to the order.\n\n", menu->items[choice - 1].name);
        } else if (choice != 0) {
            printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);
}

void generateBill(Order *order) {
    printf("\n***** BILL *****\n");
    printf("Customer Name: %s\n", order->customerName);
    printf("Ordered Items:\n");
    for (int i = 0; i < order->orderCount; i++) {
        printf("- %s - $%.2f\n", order->orderedItems[i].name, order->orderedItems[i].price);
    }
    printf("Total Amount: $%.2f\n", order->total);
    printf("*****************\n");
}

int main() {
    Menu cafeMenu;
    cafeMenu.itemCount = 0;

    addItemToMenu(&cafeMenu, "Coffee", 2.50);
    addItemToMenu(&cafeMenu, "Tea", 1.80);
    addItemToMenu(&cafeMenu, "Sandwich", 4.00);
    addItemToMenu(&cafeMenu, "Cake", 3.00);
    addItemToMenu(&cafeMenu, "Juice", 2.20);

    Order currentOrder;
    int moreOrders;
    
    do {
        createOrder(&currentOrder, &cafeMenu);
        generateBill(&currentOrder);

        printf("Would you like to take another order? (1 for Yes, 0 for No): ");
        scanf("%d", &moreOrders);
        
        if (moreOrders) {
            printf("\nStarting a new order...\n");
        }

    } while (moreOrders);

    printf("Thank you for visiting!\n");
    return 0;
}