//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct MenuItem {
    char name[30];
    float price;
} MenuItem;

typedef struct Order {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Order;

void initMenu(MenuItem menu[]) {
    strcpy(menu[0].name, "Caffeine Dream");
    menu[0].price = 4.50;

    strcpy(menu[1].name, "Whispering Chocolate");
    menu[1].price = 5.00;

    strcpy(menu[2].name, "Ethereal Matcha");
    menu[2].price = 3.75;

    strcpy(menu[3].name, "Phantom Latte");
    menu[3].price = 4.80;

    strcpy(menu[4].name, "Misty Mocha");
    menu[4].price = 4.00;

    strcpy(menu[5].name, "Galactic Tea");
    menu[5].price = 3.00;

    strcpy(menu[6].name, "Cloudy Caramel");
    menu[6].price = 4.25;

    strcpy(menu[7].name, "Cosmic Cookie");
    menu[7].price = 1.50;

    strcpy(menu[8].name, "Nebula Scone");
    menu[8].price = 2.00;

    strcpy(menu[9].name, "Solar Smoothie");
    menu[9].price = 5.50;
}

void displayMenu(MenuItem menu[]) {
    printf("Welcome to the Surreal C Cafe.\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("-----------------------------------\n");
}

void takeOrder(Order *order, MenuItem menu[]) {
    int choice;
    printf("What would you like to order? (Enter 0 to finish): \n");
    
    while (1) {
        printf("Choose an item number: ");
        scanf("%d", &choice);
        
        if (choice == 0) break;
        if (choice < 1 || choice > MAX_ITEMS) {
            printf("This choice dances in the realm of illusions. Try again!\n");
            continue;
        }
        
        order->items[order->itemCount++] = menu[choice - 1];
        printf("You have summoned %s to your table.\n", menu[choice - 1].name);
        
        if (order->itemCount >= MAX_ITEMS) {
            printf("You have reached the zenith of your order's dream! Enter 0 to finish.\n");
            break;
        }
    }
}

void printReceipt(Order *order) {
    printf("\nYour ethereal receipt:\n");
    printf("-------------------------------\n");
    float total = 0.0;

    for (int i = 0; i < order->itemCount; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
        total += order->items[i].price;
    }
    
    printf("-------------------------------\n");
    printf("Total: $%.2f\n", total);
    printf("Thank you for spiraling into the surreal with us!\n");
}

int main() {
    MenuItem menu[MAX_ITEMS];
    Order order = {.itemCount = 0};

    initMenu(menu);
    
    displayMenu(menu);
    takeOrder(&order, menu);
    printReceipt(&order);
    
    return 0;
}