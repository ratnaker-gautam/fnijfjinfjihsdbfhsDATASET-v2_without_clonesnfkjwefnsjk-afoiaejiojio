//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    int itemCount;
    MenuItem items[MAX_ITEMS];
} CafeMenu;

void initMenu(CafeMenu *menu) {
    menu->itemCount = 0;
    // Sample menu items
    strcpy(menu->items[menu->itemCount].name, "Coffee");
    menu->items[menu->itemCount].price = 2.5;
    menu->items[menu->itemCount].id = 1;
    menu->itemCount++;

    strcpy(menu->items[menu->itemCount].name, "Tea");
    menu->items[menu->itemCount].price = 2.0;
    menu->items[menu->itemCount].id = 2;
    menu->itemCount++;

    strcpy(menu->items[menu->itemCount].name, "Sandwich");
    menu->items[menu->itemCount].price = 5.0;
    menu->items[menu->itemCount].id = 3;
    menu->itemCount++;

    strcpy(menu->items[menu->itemCount].name, "Cake");
    menu->items[menu->itemCount].price = 3.5;
    menu->items[menu->itemCount].id = 4;
    menu->itemCount++;
}

void displayMenu(CafeMenu *menu) {
    printf("Cafe Menu:\n");
    for(int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", menu->items[i].id, menu->items[i].name, menu->items[i].price);
    }
}

float calculateTotal(CafeMenu *menu, int *selectedItems, int *quantities, int count) {
    float total = 0.0;
    for(int i = 0; i < count; i++) {
        int id = selectedItems[i];
        int quantity = quantities[i];
        for(int j = 0; j < menu->itemCount; j++) {
            if(menu->items[j].id == id) {
                total += menu->items[j].price * quantity;
            }
        }
    }
    return total;
}

int main() {
    CafeMenu menu;
    initMenu(&menu);
    
    int selectedItems[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int count = 0;

    while(1) {
        displayMenu(&menu);
        printf("Enter the item id to order (0 to finish): ");
        int id;
        scanf("%d", &id);
        if(id == 0) {
            break;
        }

        int found = 0;
        for(int i = 0; i < menu.itemCount; i++) {
            if(menu.items[i].id == id) {
                printf("Enter quantity for %s: ", menu.items[i].name);
                int quantity;
                scanf("%d", &quantity);
                
                selectedItems[count] = id;
                quantities[count] = quantity;
                count++;
                found = 1;
                break;
            }
        }
        
        if(!found) {
            printf("Item not found. Please try again.\n");
        }
    }

    float total = calculateTotal(&menu, selectedItems, quantities, count);
    printf("Your total bill is: $%.2f\n", total);
    printf("Thank you for visiting our cafe!\n");

    return 0;
}