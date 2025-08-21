//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Menu;

void initializeMenu(Menu *menu) {
    menu->itemCount = 0;
}

void addItemToMenu(Menu *menu, const char *name, float price) {
    if(menu->itemCount < MAX_ITEMS) {
        strncpy(menu->items[menu->itemCount].name, name, MAX_NAME_LENGTH);
        menu->items[menu->itemCount].price = price;
        menu->items[menu->itemCount].quantity = 0;
        menu->itemCount++;
    } else {
        printf("Menu is full, cannot add more items.\n");
    }
}

void displayMenu(const Menu *menu) {
    printf("\n===== Cafe Menu =====\n");
    for(int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("======================\n");
}

void takeOrder(const Menu *menu) {
    int itemNo;
    int quantity;
    float total = 0.0f;

    printf("Enter the item number to order (0 to finish): ");
    while(1) {
        scanf("%d", &itemNo);
        if(itemNo == 0) {
            break;
        } else if(itemNo > 0 && itemNo <= menu->itemCount) {
            printf("Enter quantity for %s: ", menu->items[itemNo - 1].name);
            scanf("%d", &quantity);
            total += menu->items[itemNo - 1].price * quantity;
            printf("Added %d x %s to your order.\n", quantity, menu->items[itemNo - 1].name);
        } else {
            printf("Invalid item number, please try again.\n");
        }
        printf("Enter the item number to order (0 to finish): ");
    }
    printf("Your total is: $%.2f\n", total);
}

void printReceipt(const Menu *menu) {
    printf("\n===== Receipt =====\n");
    printf("Item\t\tPrice\tQuantity\n");
    printf("-------------------------------\n");
    for(int i = 0; i < menu->itemCount; i++) {
        if(menu->items[i].quantity > 0) {
            printf("%s\t$%.2f\t%d\n", menu->items[i].name, menu->items[i].price, menu->items[i].quantity);
        }
    }
    printf("=====================\n");
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);
    
    addItemToMenu(&cafeMenu, "Coffee", 2.50);
    addItemToMenu(&cafeMenu, "Tea", 2.00);
    addItemToMenu(&cafeMenu, "Sandwich", 5.00);
    addItemToMenu(&cafeMenu, "Cake", 3.50);
    addItemToMenu(&cafeMenu, "Soda", 1.50);
    
    displayMenu(&cafeMenu);
    
    takeOrder(&cafeMenu);
    
    printReceipt(&cafeMenu);
    
    return 0;
}