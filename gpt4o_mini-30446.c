//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct MenuItem {
    char name[50];
    float price;
};

struct Order {
    struct MenuItem items[MAX_ITEMS];
    int quantity[MAX_ITEMS];
    int total_items;
};

void displayMenu(struct MenuItem menu[], int size) {
    printf("\nWelcome to the Café of Love! Here’s our menu:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("------------------------------------------------\n");
}

void addItem(struct Order *order, struct MenuItem item, int qty) {
    order->items[order->total_items] = item;
    order->quantity[order->total_items] = qty;
    order->total_items++;
}

void displayOrder(struct Order order) {
    printf("\nYour Order:\n");
    printf("------------------------------------------------\n");
    float total = 0.0;
    for (int i = 0; i < order.total_items; i++) {
        printf("%s x%d - $%.2f\n", order.items[i].name, order.quantity[i], order.items[i].price * order.quantity[i]);
        total += order.items[i].price * order.quantity[i];
    }
    printf("------------------------------------------------\n");
    printf("Total Amount: $%.2f\n", total);
}

float calculateDiscount(float total) {
    if (total > 50) {
        return total * 0.10; // 10% discount
    }
    return 0.0;
}

int main() {
    struct MenuItem menu[] = {
        {"Love Latte", 4.50},
        {"Passionate Pasta", 12.00},
        {"Heart Cake", 6.50},
        {"Romantic Risotto", 15.00},
        {"Sweetheart Sandwich", 8.00}
    };

    int menuSize = sizeof(menu) / sizeof(menu[0]);
    struct Order order;
    order.total_items = 0;

    char choice;
    do {
        displayMenu(menu, menuSize);
        printf("Would you like to order something? (y/n): ");
        scanf(" %c", &choice);

        if (choice == 'y') {
            int itemNumber, qty;
            printf("Enter the item number you wish to order: ");
            scanf("%d", &itemNumber);
            if (itemNumber < 1 || itemNumber > menuSize) {
                printf("Invalid item number! Please try again.\n");
                continue;
            }
            printf("Enter quantity: ");
            scanf("%d", &qty);

            addItem(&order, menu[itemNumber - 1], qty);
            printf("You’ve added %d x %s to your order.\n", qty, menu[itemNumber - 1].name);
        }

    } while (choice == 'y');

    if (order.total_items > 0) {
        displayOrder(order);
        float total = 0.0;
        for (int i = 0; i < order.total_items; i++) {
            total += order.items[i].price * order.quantity[i];
        }
        float discount = calculateDiscount(total);
        total -= discount;
        
        if (discount > 0) {
            printf("You received a discount of $%.2f\n", discount);
        }
        printf("Your final amount to be paid: $%.2f\n", total);
    } else {
        printf("No items ordered. Come back for more romance!\n");
    }

    printf("Thank you for visiting the Café of Love! Until next time...\n");

    return 0;
}