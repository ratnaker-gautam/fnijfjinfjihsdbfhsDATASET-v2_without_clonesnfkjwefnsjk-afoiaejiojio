//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    char customerName[MAX_NAME_LEN];
    int orderedItems[MAX_ITEMS];
    int quantity[MAX_ITEMS];
    int itemCount;
} Order;

void displayMenu(Menu *menu) {
    printf("\n=== Cafe Menu ===\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - %.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("===================\n");
}

float calculateTotal(Order *order, Menu *menu) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        total += menu->items[order->orderedItems[i]].price * order->quantity[i];
    }
    return total;
}

void printBill(Order *order, Menu *menu) {
    printf("\n=== Bill for %s ===\n", order->customerName);
    printf("Item\t\tQuantity\tPrice\n");
    printf("---------------------------------------\n");
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s\t\t%d\t\t%.2f\n", menu->items[order->orderedItems[i]].name, order->quantity[i], menu->items[order->orderedItems[i]].price * order->quantity[i]);
    }
    printf("---------------------------------------\n");
    printf("Total: \t\t\t%.2f\n", calculateTotal(order, menu));
    printf("===========================\n");
}

void takeOrder(Menu *menu, Order *order) {
    char input[MAX_NAME_LEN];
    printf("Enter customer name: ");
    fgets(order->customerName, MAX_NAME_LEN, stdin);
    order->customerName[strcspn(order->customerName, "\n")] = 0; // Remove trailing newline
    order->itemCount = 0;

    while (1) {
        displayMenu(menu);
        printf("Select item number to order (or 0 to finish): ");
        fgets(input, sizeof(input), stdin);
        int itemNumber = atoi(input);

        if (itemNumber == 0) {
            break;
        } else if (itemNumber < 1 || itemNumber > menu->count) {
            printf("Invalid item number. Please try again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu->items[itemNumber - 1].name);
        fgets(input, sizeof(input), stdin);
        int quantity = atoi(input);

        order->orderedItems[order->itemCount] = itemNumber - 1;
        order->quantity[order->itemCount] = quantity;
        order->itemCount++;
    }
}

void initializeMenu(Menu *menu) {
    menu->count = 5;
    strcpy(menu->items[0].name, "Coffee");
    menu->items[0].price = 2.50;
    strcpy(menu->items[1].name, "Tea");
    menu->items[1].price = 1.50;
    strcpy(menu->items[2].name, "Sandwich");
    menu->items[2].price = 3.00;
    strcpy(menu->items[3].name, "Salad");
    menu->items[3].price = 4.00;
    strcpy(menu->items[4].name, "Cake");
    menu->items[4].price = 2.00;
}

int main() {
    Menu menu;
    Order order;

    initializeMenu(&menu);

    while (1) {
        printf("\n*** Welcome to the Cafe Billing System ***\n");
        takeOrder(&menu, &order);
        if (order.itemCount > 0) {
            printBill(&order, &menu);
        }
        printf("\nWould you like to take another order? (y/n): ");
        char again;
        scanf(" %c", &again);
        getchar(); // Clear the newline character after scanf
        if (again != 'y') {
            break;
        }
    }

    printf("Thank you for using the Cafe Billing System!\n");
    return 0;
}