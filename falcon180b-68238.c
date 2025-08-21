//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 20
#define MAX_PRICE 100

struct item {
    char name[MAX_NAME_LENGTH];
    int price;
};

struct order {
    int num_items;
    struct item items[MAX_ITEMS];
};

int main() {
    // Initialize menu
    struct item menu[MAX_ITEMS] = {{"Coffee", 50}, {"Tea", 30}, {"Cake", 80}, {"Cookie", 20}};
    int num_menu_items = sizeof(menu) / sizeof(menu[0]);

    // Initialize order
    struct order order = {0, {}};

    int choice;
    do {
        printf("Cafe Menu:\n");
        for (int i = 0; i < num_menu_items; i++) {
            printf("%d. %s - $%d\n", i + 1, menu[i].name, menu[i].price);
        }
        printf("\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice >= 1 && choice <= num_menu_items) {
            struct item* item = &menu[choice - 1];
            order.items[order.num_items++] = *item;
            printf("Item added to order: %s - $%d\n", item->name, item->price);
        } else {
            printf("Invalid choice.\n");
        }
        printf("\n");
        printf("Order Summary:\n");
        for (int i = 0; i < order.num_items; i++) {
            printf("%s - $%d\n", order.items[i].name, order.items[i].price);
        }
        printf("\n");
        printf("Total price: $%d\n", order.num_items * order.items[0].price);
        printf("\n");
    } while (choice!= 0);

    return 0;
}