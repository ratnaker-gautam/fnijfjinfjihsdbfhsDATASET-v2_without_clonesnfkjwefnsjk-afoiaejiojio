//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct {
    char name[30];
    float price;
} MenuItem;

typedef struct {
    char name[50];
    char ordered_items[MAX_ITEMS][30];
    int item_count;
    float total;
} CustomerOrder;

void initialize_menu(MenuItem menu[], int *item_count) {
    strcpy(menu[0].name, "Espresso");
    menu[0].price = 2.50;
    
    strcpy(menu[1].name, "Cappuccino");
    menu[1].price = 3.00;
    
    strcpy(menu[2].name, "Latte");
    menu[2].price = 3.50;
    
    strcpy(menu[3].name, "Tea");
    menu[3].price = 1.50;
    
    strcpy(menu[4].name, "Bagel");
    menu[4].price = 1.75;

    *item_count = 5;
}

void display_menu(MenuItem menu[], int item_count) {
    printf("\n----- Menu -----\n");
    for (int i = 0; i < item_count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("-----------------\n");
}

void take_order(CustomerOrder *order, MenuItem menu[], int item_count) {
    int choice;
    printf("\nEnter your name: ");
    fgets(order->name, sizeof(order->name), stdin);
    order->name[strcspn(order->name, "\n")] = 0; // Remove newline character

    order->item_count = 0;
    order->total = 0.0;

    while (1) {
        printf("Select item number to order (0 to finish): ");
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }
        if (choice < 1 || choice > item_count) {
            printf("Invalid choice! Please select again.\n");
            continue;
        }

        strcpy(order->ordered_items[order->item_count], menu[choice - 1].name);
        order->total += menu[choice - 1].price;
        order->item_count++;
    }
}

void print_bill(CustomerOrder order) {
    printf("\n----- Bill -----\n");
    printf("Customer Name: %s\n", order.name);
    printf("Items Ordered:\n");

    for (int i = 0; i < order.item_count; i++) {
        printf("- %s\n", order.ordered_items[i]);
    }
    printf("Total Amount: $%.2f\n", order.total);
    printf("-----------------\n");
}

int main() {
    MenuItem menu[MAX_ITEMS];
    int item_count;
    CustomerOrder order;

    initialize_menu(menu, &item_count);

    display_menu(menu, item_count);
    take_order(&order, menu, item_count);
    print_bill(order);

    return 0;
}