//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define ITEM_NAME_LENGTH 30

typedef struct {
    char name[ITEM_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

MenuItem menu[MAX_ITEMS];
int item_count = 0;

void addMenuItem(const char* name, float price) {
    if (item_count < MAX_ITEMS) {
        strncpy(menu[item_count].name, name, ITEM_NAME_LENGTH);
        menu[item_count].price = price;
        menu[item_count].quantity = 0;
        item_count++;
    } else {
        printf("Menu is full! Cannot add more items.\n");
    }
}

void displayMenu() {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < item_count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("------------------\n");
}

void orderItem() {
    int choice, qty;
    displayMenu();
    printf("Select an item to order (1-%d): ", item_count);
    scanf("%d", &choice);

    if (choice < 1 || choice > item_count) {
        printf("Invalid choice! Please try again.\n");
        return;
    }

    printf("Enter quantity for %s: ", menu[choice - 1].name);
    scanf("%d", &qty);
    
    if (qty < 0) {
        printf("Quantity cannot be negative!\n");
        return;
    }

    menu[choice - 1].quantity += qty;
    printf("Added %d x %s to your order.\n", qty, menu[choice - 1].name);
}

void printBill() {
    float total = 0.0;
    printf("\n--- Your Bill ---\n");
    for (int i = 0; i < item_count; i++) {
        if (menu[i].quantity > 0) {
            float item_total = menu[i].price * menu[i].quantity;
            printf("%s x %d = $%.2f\n", menu[i].name, menu[i].quantity, item_total);
            total += item_total;
        }
    }
    printf("------------------\n");
    printf("Total: $%.2f\n", total);
}

void clearOrder() {
    for (int i = 0; i < item_count; i++) {
        menu[i].quantity = 0;
    }
    printf("Order cleared.\n");
}

int main() {
    int option;

    // Adding some sample menu items
    addMenuItem("Coffee", 2.50);
    addMenuItem("Tea", 1.50);
    addMenuItem("Sandwich", 5.00);
    addMenuItem("Cake", 3.00);
    addMenuItem("Pasta", 7.00);

    do {
        printf("\n--- Cafe Billing System ---\n");
        printf("1. Show Menu\n");
        printf("2. Order Item\n");
        printf("3. Print Bill\n");
        printf("4. Clear Order\n");
        printf("5. Quit\n");
        printf("Choose an option: ");
        
        scanf("%d", &option);
        
        switch (option) {
            case 1:
                displayMenu();
                break;
            case 2:
                orderItem();
                break;
            case 3:
                printBill();
                break;
            case 4:
                clearOrder();
                break;
            case 5:
                printf("Thank you for using the Cafe Billing System!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
                break;
        }
    } while (option != 5);

    return 0;
}