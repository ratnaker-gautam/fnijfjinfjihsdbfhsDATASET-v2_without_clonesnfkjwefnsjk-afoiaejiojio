//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: accurate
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

void initializeMenu(Menu* menu) {
    menu->itemCount = 0;
}

void addItem(Menu* menu, const char* name, float price) {
    if (menu->itemCount < MAX_ITEMS) {
        strcpy(menu->items[menu->itemCount].name, name);
        menu->items[menu->itemCount].price = price;
        menu->items[menu->itemCount].quantity = 0;
        menu->itemCount++;
    } else {
        printf("Menu is full! Can't add more items.\n");
    }
}

void displayMenu(const Menu* menu) {
    printf("\n--- Café Menu ---\n");
    for (int i = 0; i < menu->itemCount; ++i) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("-------------------\n");
}

void orderItem(Menu* menu) {
    int choice, quantity;

    printf("Enter the item number you want to order: ");
    scanf("%d", &choice);
    
    if (choice < 1 || choice > menu->itemCount) {
        printf("Invalid choice. Please try again.\n");
        return;
    }

    printf("Enter quantity for %s: ", menu->items[choice - 1].name);
    scanf("%d", &quantity);
    
    if(quantity <= 0) {
        printf("Please enter a valid quantity.\n");
        return;
    }
  
    menu->items[choice - 1].quantity += quantity;
    printf("Added %d x %s to your order.\n", quantity, menu->items[choice - 1].name);
}

void generateBill(const Menu* menu) {
    float total = 0;

    printf("\n--- Your Order Bill ---\n");
    for (int i = 0; i < menu->itemCount; ++i) {
        if (menu->items[i].quantity > 0) {
            float itemTotal = menu->items[i].price * menu->items[i].quantity;
            total += itemTotal;
            printf("%s x %d = $%.2f\n", menu->items[i].name, menu->items[i].quantity, itemTotal);
        }
    }
    
    printf("-------------------\n");
    printf("Grand Total: $%.2f\n", total);
}

void resetOrder(Menu* menu) {
    for (int i = 0; i < menu->itemCount; ++i) {
        menu->items[i].quantity = 0;
    }
    printf("Order reset successfully.\n");
}

int main() {
    Menu cafeMenu;
    int choice;

    initializeMenu(&cafeMenu);
    addItem(&cafeMenu, "Coffee", 2.50);
    addItem(&cafeMenu, "Tea", 2.00);
    addItem(&cafeMenu, "Sandwich", 5.00);
    addItem(&cafeMenu, "Salad", 4.50);
    addItem(&cafeMenu, "Cake", 3.00);

    do {
        printf("\n--- Menu Options ---\n");
        printf("1. Display Menu\n");
        printf("2. Order Item\n");
        printf("3. Generate Bill\n");
        printf("4. Reset Order\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMenu(&cafeMenu);
                break;
            case 2:
                orderItem(&cafeMenu);
                break;
            case 3:
                generateBill(&cafeMenu);
                break;
            case 4:
                resetOrder(&cafeMenu);
                break;
            case 5:
                printf("Thank you! Visit again!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}