//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

void initializeMenu(Menu *menu) {
    menu->count = 5;
    strcpy(menu->items[0].name, "Coffee");
    menu->items[0].price = 2.5;

    strcpy(menu->items[1].name, "Tea");
    menu->items[1].price = 1.5;

    strcpy(menu->items[2].name, "Sandwich");
    menu->items[2].price = 3.0;

    strcpy(menu->items[3].name, "Cake");
    menu->items[3].price = 2.0;

    strcpy(menu->items[4].name, "Juice");
    menu->items[4].price = 2.5;
}

void displayMenu(Menu *menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

float calculateBill(int selections[], int quantities[], int count, Menu *menu) {
    float total = 0;
    for (int i = 0; i < count; i++) {
        if (selections[i] > 0) {
            total += menu->items[selections[i] - 1].price * quantities[i];
        }
    }
    return total;
}

int main() {
    Menu menu;
    initializeMenu(&menu);
    int selections[MAX_ITEMS] = {0};
    int quantities[MAX_ITEMS] = {0};
    int orderCount = 0;
    char choice;

    do {
        displayMenu(&menu);
        printf("Enter the item number to order (0 to finish): ");
        int itemNumber;
        scanf("%d", &itemNumber);

        if (itemNumber == 0) {
            break; // Finish ordering
        } else if (itemNumber < 1 || itemNumber > menu.count) {
            printf("Invalid item number, please try again.\n");
            continue;
        }

        printf("Enter the quantity for %s: ", menu.items[itemNumber - 1].name);
        int quantity;
        scanf("%d", &quantity);
        
        selections[orderCount] = itemNumber; // Store selected item
        quantities[orderCount] = quantity;    // Store quantity
        orderCount++;

        printf("Do you want to add another item? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');

    float totalBill = calculateBill(selections, quantities, orderCount, &menu);
    printf("Total Bill: $%.2f\n", totalBill);
    
    // Generating the final receipt
    printf("\n--- Receipt ---\n");
    for (int i = 0; i < orderCount; i++) {
        if (selections[i] > 0) {
            printf("%s x%d - $%.2f\n", menu.items[selections[i] - 1].name, 
                   quantities[i], 
                   menu.items[selections[i] - 1].price * quantities[i]);
        }
    }
    printf("Total Amount: $%.2f\n", totalBill);
    
    return 0;
}