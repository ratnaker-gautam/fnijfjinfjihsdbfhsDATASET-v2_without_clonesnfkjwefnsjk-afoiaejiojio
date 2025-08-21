//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    int itemCode;
    char itemName[50];
    int quantity;
} OrderItem;

MenuItem menu[MAX_ITEMS];
int menuCount = 0;

void loadMenu() {
    strcpy(menu[menuCount].name, "Espresso");
    menu[menuCount++].price = 2.50;

    strcpy(menu[menuCount].name, "Cappuccino");
    menu[menuCount++].price = 3.50;

    strcpy(menu[menuCount].name, "Latte");
    menu[menuCount++].price = 4.00;

    strcpy(menu[menuCount].name, "Tea");
    menu[menuCount++].price = 1.75;

    strcpy(menu[menuCount].name, "Sandwich");
    menu[menuCount++].price = 5.00;

    strcpy(menu[menuCount].name, "Cake");
    menu[menuCount++].price = 2.00;
}

void showMenu() {
    printf("\n--- Café Menu ---\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void takeOrder(OrderItem *order, int *orderCount) {
    int choice, quantity;
    char more;

    do {
        printf("\nEnter the item code (1 to %d): ", menuCount);
        scanf("%d", &choice);
        
        if (choice < 1 || choice > menuCount) {
            printf("Invalid choice! Please choose again.\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &quantity);

        order[*orderCount].itemCode = choice - 1;
        strcpy(order[*orderCount].itemName, menu[choice - 1].name);
        order[*orderCount].quantity = quantity;
        (*orderCount)++;

        printf("Do you want to order another item? (y/n): ");
        scanf(" %c", &more);
    } while (more == 'y' && *orderCount < MAX_ITEMS);
}

void printBill(OrderItem *order, int orderCount) {
    float total = 0.0;

    printf("\n--- Bill ---\n");
    printf("Item Name        Quantity   Price     Total\n");
    printf("-------------------------------------------------\n");

    for (int i = 0; i < orderCount; i++) {
        float itemTotal = order[i].quantity * menu[order[i].itemCode].price;
        printf("%-15s %5d        $%.2f     $%.2f\n", 
                order[i].itemName, 
                order[i].quantity, 
                menu[order[i].itemCode].price,
                itemTotal);
        total += itemTotal;
    }

    printf("-------------------------------------------------\n");
    printf("Total Amount: $%.2f\n", total);
}

int main() {
    OrderItem order[MAX_ITEMS];
    int orderCount = 0;

    loadMenu();

    showMenu();
    takeOrder(order, &orderCount);
    printBill(order, orderCount);

    return 0;
}