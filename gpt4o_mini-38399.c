//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define ITEM_NAME_LENGTH 30

struct MenuItem {
    char name[ITEM_NAME_LENGTH];
    float price;
};

struct Order {
    int item_index[MAX_ITEMS];
    int quantity[MAX_ITEMS];
    int count;
};

void displayMenu(struct MenuItem menu[], int size) {
    printf("\n========= Cafe Menu =========\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("==============================\n");
}

void takeOrder(struct Order *order, struct MenuItem menu[], int size) {
    int choice, qty;
    char another;
    order->count = 0;

    do {
        printf("Enter item number (1 to %d): ", size);
        scanf("%d", &choice);
        choice--; // adjust for 0 indexing

        if(choice < 0 || choice >= size) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &qty);
        if(qty <= 0) {
            printf("Invalid quantity. Must be 1 or more.\n");
            continue;
        }

        order->item_index[order->count] = choice;
        order->quantity[order->count] = qty;
        order->count++;

        printf("Do you want to order another item? (y/n): ");
        scanf(" %c", &another);
    } while (another == 'y' && order->count < MAX_ITEMS);
}

float calculateTotal(struct Order *order, struct MenuItem menu[], int size) {
    float total = 0.0;
    for (int i = 0; i < order->count; i++) {
        int index = order->item_index[i];
        total += menu[index].price * order->quantity[i];
    }
    return total;
}

void printReceipt(struct Order *order, struct MenuItem menu[], float total) {
    printf("\n========= Receipt =========\n");
    for (int i = 0; i < order->count; i++) {
        int index = order->item_index[i];
        printf("%s x%d - $%.2f\n", menu[index].name, order->quantity[i], menu[index].price * order->quantity[i]);
    }
    printf("===============================\n");
    printf("Total Amount Due: $%.2f\n", total);
    printf("===============================\n");
}

int main() {
    struct MenuItem menu[] = {
        {"Coffee", 2.50},
        {"Tea", 2.00},
        {"Sandwich", 5.00},
        {"Burger", 7.50},
        {"Cake", 3.00}
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);
    struct Order order;

    while (1) {
        displayMenu(menu, menuSize);
        takeOrder(&order, menu, menuSize);
        float total = calculateTotal(&order, menu, menuSize);
        printReceipt(&order, menu, total);

        char anotherOrder;
        printf("Do you want to place another order? (y/n): ");
        scanf(" %c", &anotherOrder);
        if (anotherOrder != 'y') {
            break;
        }
    }

    printf("Thank you for visiting our cafe!\n");
    return 0;
}