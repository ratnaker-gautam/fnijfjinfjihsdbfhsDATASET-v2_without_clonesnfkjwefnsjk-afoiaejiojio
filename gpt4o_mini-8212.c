//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 30
#define MAX_ORDER_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    char order[MAX_ORDER_LENGTH];
    float total;
} Bill;

void printWelcomeMessage() {
    printf("Welcome to The Last Cafe!\n");
    printf("Where weary wanderers find solace and sustenance.\n");
    printf("====================================\n");
}

void loadMenu(Menu* menu) {
    strcpy(menu->items[0].name, "Canned Beans");
    menu->items[0].price = 3.5;

    strcpy(menu->items[1].name, "Mutant Rat Stew");
    menu->items[1].price = 5.0;

    strcpy(menu->items[2].name, "Salvaged Jerky");
    menu->items[2].price = 2.0;

    strcpy(menu->items[3].name, "Radiation Smoothie");
    menu->items[3].price = 4.0;

    strcpy(menu->items[4].name, "Dried Fruits");
    menu->items[4].price = 2.5;

    menu->count = 5;
}

void displayMenu(Menu* menu) {
    printf("Survivors Menu:\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void recordOrder(Bill* bill, Menu* menu) {
    printf("Enter your name, brave survivor: ");
    fgets(bill->customerName, MAX_NAME_LENGTH, stdin);
    bill->customerName[strcspn(bill->customerName, "\n")] = 0; // Remove newline

    strcpy(bill->order, "");
    bill->total = 0;
    
    int choice;
    printf("Please choose your items by number, or enter 0 to finish your order:\n");
    while (1) {
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= menu->count) {
            strcat(bill->order, menu->items[choice - 1].name);
            strcat(bill->order, ", ");
            bill->total += menu->items[choice - 1].price;
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }
    
    // Remove the last comma and space from the order string
    if (strlen(bill->order) > 2) {
        bill->order[strlen(bill->order) - 2] = '\0'; // Remove ", "
    }
}

void printBill(Bill* bill) {
    printf("====================================\n");
    printf("Bill for %s:\n", bill->customerName);
    printf("Ordered: %s\n", bill->order);
    printf("Total: $%.2f\n", bill->total);
    printf("Thank you for fueling your journey!\n");
    printf("====================================\n");
}

int main() {
    Menu cafeMenu;
    Bill customerBill;

    printWelcomeMessage();
    loadMenu(&cafeMenu);
    displayMenu(&cafeMenu);
    
    getchar(); // Clearing newline from input buffer
    recordOrder(&customerBill, &cafeMenu);
    printBill(&customerBill);

    return 0;
}