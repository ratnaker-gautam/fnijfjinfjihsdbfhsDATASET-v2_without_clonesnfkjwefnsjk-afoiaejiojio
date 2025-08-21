//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Order;

void printMenu(MenuItem menu[], int size) {
    printf("Welcome to The Enchanted Cafe!\n");
    printf("--------------------------------\n");
    printf("Menu:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - Gold %.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("--------------------------------\n");
}

void addItemToOrder(Order* order, MenuItem menu[], int menuSize, int menuIndex, int qty) {
    if (order->itemCount < MAX_ITEMS) {
        strcpy(order->items[order->itemCount].name, menu[menuIndex].name);
        order->items[order->itemCount].price = menu[menuIndex].price;
        order->items[order->itemCount].quantity = qty;
        order->itemCount++;
        printf("You have added %d x %s to your order.\n", qty, menu[menuIndex].name);
    } else {
        printf("Alas, you cannot add more items to your order!\n");
    }
}

void printOrderSummary(Order* order) {
    printf("\nYour Order Summary:\n");
    printf("-------------------\n");
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        float itemTotal = order->items[i].price * order->items[i].quantity;
        printf("%d x %s: Gold %.2f\n", order->items[i].quantity, order->items[i].name, itemTotal);
        total += itemTotal;
    }
    printf("-------------------\n");
    printf("Total: Gold %.2f\n", total);
}

int main() {
    MenuItem menu[] = {
        {"Bread of Life", 2.50},
        {"Mighty Mead", 5.00},
        {"Elven Salad", 3.75},
        {"Dragon Steak", 12.50},
        {"Wizards Brew", 4.25},
        {"Potion of Strength", 6.00}
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    Order order;
    order.itemCount = 0;
    char continueOrdering;

    printf("Greetings, noble patron!\n");
    printf("What be thy name? ");
    fgets(order.customerName, sizeof(order.customerName), stdin);
    order.customerName[strcspn(order.customerName, "\n")] = 0; // Remove newline character

    do {
        printMenu(menu, menuSize);
        int choice, qty;

        printf("Choose the number of the item ye desire: ");
        scanf("%d", &choice);
        choice--;  // Adjust for array index

        if (choice >= 0 && choice < menuSize) {
            printf("How many dost thou wish to order of %s? ", menu[choice].name);
            scanf("%d", &qty);
            addItemToOrder(&order, menu, menuSize, choice, qty);
        } else {
            printf("Alas, that item is not upon our menu!\n");
        }

        printf("Would you like to add more items? (Y/N): ");
        getchar(); // Clear the input buffer
        continueOrdering = getchar();
    } while (continueOrdering == 'Y' || continueOrdering == 'y');

    printOrderSummary(&order);
    printf("Thank you for visiting The Enchanted Cafe, %s! May thy path be filled with magic!\n", order.customerName);

    return 0;
}