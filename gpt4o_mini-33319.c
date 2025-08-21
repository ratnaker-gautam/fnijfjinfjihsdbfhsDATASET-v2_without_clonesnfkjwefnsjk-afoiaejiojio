//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    char itemName[50];
    int quantity;
} Order;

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
    printf("---- Cafe Menu ----\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu->items[i].name, menu->items[i].price);
    }
    printf("--------------------\n");
}

void takeOrders(Order *orders, int *orderCount, Menu *menu) {
    int choice, quantity;
    char more;
    
    do {
        printf("Select an item by number (1-%d): ", menu->count);
        scanf("%d", &choice);
        
        if (choice < 1 || choice > menu->count) {
            printf("Invalid choice! Please select again.\n");
            continue;
        }
        
        printf("Enter the quantity of %s: ", menu->items[choice - 1].name);
        scanf("%d", &quantity);
        
        strcpy(orders[*orderCount].itemName, menu->items[choice - 1].name);
        orders[*orderCount].quantity = quantity;
        (*orderCount)++;
        
        printf("Do you want to order more? (y/n): ");
        scanf(" %c", &more);
        
    } while (more == 'y' || more == 'Y');
}

void calculateBill(Order *orders, int orderCount, Menu *menu) {
    float total = 0;
    printf("\n---- Bill Summary ----\n");
    for (int i = 0; i < orderCount; i++) {
        for (int j = 0; j < menu->count; j++) {
            if (strcmp(orders[i].itemName, menu->items[j].name) == 0) {
                float itemTotal = orders[i].quantity * menu->items[j].price;
                printf("%s x %d - $%.2f\n", orders[i].itemName, orders[i].quantity, itemTotal);
                total += itemTotal;
            }
        }
    }
    printf("----------------------\n");
    printf("Total Bill: $%.2f\n", total);
}

int main() {
    Menu menu;
    Order orders[MAX_ITEMS];
    int orderCount = 0;
    
    initializeMenu(&menu);
    displayMenu(&menu);
    takeOrders(orders, &orderCount, &menu);
    calculateBill(orders, orderCount, &menu);
    
    return 0;
}