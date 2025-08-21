//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME 50
#define MAX_PRICE 10

typedef struct {
    char name[MAX_NAME];
    float price;
} item;

item menu[MAX_ITEMS];
int num_items;

void add_item(item* new_item) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Menu is full.\n");
        exit(1);
    }

    strcpy(menu[num_items].name, new_item->name);
    menu[num_items].price = new_item->price;

    num_items++;
}

void print_menu() {
    printf("Menu:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu[i].name, menu[i].price);
    }
}

void take_order(int customer_id) {
    printf("Customer %d's order:\n", customer_id);

    int order_size = 0;
    char order[MAX_NAME][MAX_NAME];

    while (order_size < MAX_ITEMS) {
        printf("Enter item name (leave blank to finish): ");
        scanf("%s", order[order_size]);

        if (strcmp(order[order_size], "") == 0) {
            break;
        }

        for (int i = 0; i < num_items; i++) {
            if (strcmp(order[order_size], menu[i].name) == 0) {
                printf("Adding %s to order...\n", order[order_size]);
                order_size++;
                break;
            }
        }
    }

    printf("Customer %d's order:\n", customer_id);
    for (int i = 0; i < order_size; i++) {
        printf("%s - $%.2f\n", order[i], menu[i].price);
    }

    printf("Total cost of order: $%.2f\n", (float)order_size * menu[0].price);
}

int main() {
    int choice;

    do {
        printf("Cafe Billing System\n");
        printf("1. Add item to menu\n");
        printf("2. Print menu\n");
        printf("3. Take order\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Add item to menu
                item new_item;
                printf("Enter item name: ");
                scanf("%s", new_item.name);
                printf("Enter item price: $");
                scanf("%f", &new_item.price);
                add_item(&new_item);
                break;

            case 2:
                // Print menu
                print_menu();
                break;

            case 3:
                // Take order
                int customer_id;
                printf("Enter customer ID: ");
                scanf("%d", &customer_id);
                take_order(customer_id);
                break;

            case 4:
                // Exit
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}