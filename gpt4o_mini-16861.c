//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct {
    char name[30];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

void initializeMenu(Menu *menu) {
    menu->count = 0;
    // Sample menu items
    MenuItem item1 = {"Coffee", 2.50};
    MenuItem item2 = {"Tea", 1.75};
    MenuItem item3 = {"Sandwich", 3.75};
    MenuItem item4 = {"Cake", 4.20};
    MenuItem item5 = {"Juice", 2.00};

    menu->items[menu->count++] = item1;
    menu->items[menu->count++] = item2;
    menu->items[menu->count++] = item3;
    menu->items[menu->count++] = item4;
    menu->items[menu->count++] = item5;
}

void displayMenu(Menu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

float calculateTotal(int *order, int choiceCount, Menu *menu) {
    float total = 0.0;
    for (int i = 0; i < choiceCount; i++) {
        if (order[i] >= 0 && order[i] < menu->count) {
            total += menu->items[order[i]].price;
        }
    }
    return total;
}

void billingProcess(Menu *menu) {
    int order[MAX_ITEMS] = {0};
    int choiceCount = 0;
    int exitFlag = 0;

    while (!exitFlag) {
        displayMenu(menu);
        printf("Please enter the item number to order (0 to finish): ");
        int choice;
        scanf("%d", &choice);

        if (choice == 0) {
            exitFlag = 1;
        } else if (choice > 0 && choice <= menu->count) {
            order[choiceCount++] = choice - 1; // adjust for 0-index
            printf("You have added %s to your order.\n", menu->items[choice - 1].name);
        } else {
            printf("Invalid choice. Please select a valid item.\n");
        }
    }

    float total = calculateTotal(order, choiceCount, menu);
    printf("\n--- Final Bill ---\n");
    for (int i = 0; i < choiceCount; i++) {
        if (order[i] >= 0 && order[i] < menu->count) {
            printf("%s - $%.2f\n", menu->items[order[i]].name, menu->items[order[i]].price);
        }
    }
    printf("Total Amount Due: $%.2f\n", total);
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);
    billingProcess(&cafeMenu);
    return 0;
}