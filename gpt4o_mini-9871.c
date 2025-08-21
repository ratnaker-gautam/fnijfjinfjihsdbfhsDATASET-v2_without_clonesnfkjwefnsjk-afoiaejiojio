//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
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

void addItem(Menu *menu, const char *name, float price, int quantity) {
    if (menu->itemCount < MAX_ITEMS) {
        strcpy(menu->items[menu->itemCount].name, name);
        menu->items[menu->itemCount].price = price;
        menu->items[menu->itemCount].quantity = quantity;
        menu->itemCount++;
    } else {
        printf("Menu is full, cannot add more items.\n");
    }
}

void displayMenu(Menu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f (Available: %d)\n", 
               i + 1, menu->items[i].name, 
               menu->items[i].price, 
               menu->items[i].quantity);
    }
}

float calculateTotal(Menu *menu, int *orderedItems, int size) {
    float total = 0.0;
    for (int i = 0; i < size; i++) {
        int index = orderedItems[i] - 1;
        if (index >= 0 && index < menu->itemCount) {
            total += menu->items[index].price;
            menu->items[index].quantity--; // Reduce available quantity
        }
    }
    return total;
}

void printBill(Menu *menu, int *orderedItems, int size) {
    printf("\n--- Bill Details ---\n");
    printf("| Item Name      | Price   |\n");
    printf("-------------------------------\n");
    for (int i = 0; i < size; i++) {
        int index = orderedItems[i] - 1;
        if (index >= 0 && index < menu->itemCount) {
            printf("| %-14s | $%.2f |\n", 
                   menu->items[index].name, 
                   menu->items[index].price);
        }
    }
    printf("-------------------------------\n");
    printf("Total Amount: $%.2f\n", calculateTotal(menu, orderedItems, size));
}

int main() {
    Menu menu = {.itemCount = 0};
    addItem(&menu, "Coffee", 2.50, 10);
    addItem(&menu, "Tea", 2.00, 20);
    addItem(&menu, "Sandwich", 5.00, 15);
    addItem(&menu, "Croissant", 3.00, 12);
    addItem(&menu, "Cake", 4.00, 10);
    
    int orderedItems[MAX_ITEMS] = {0};
    int orderCount = 0;
    
    displayMenu(&menu);
    
    printf("\nEnter the item numbers you want to order (0 to finish): ");
    while (1) {
        int choice;
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }
        if (choice > 0 && choice <= menu.itemCount) {
            orderedItems[orderCount++] = choice;
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }
    
    printBill(&menu, orderedItems, orderCount);
    
    return 0;
}