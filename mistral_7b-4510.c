//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MENU_ITEMS 50
#define MAX_ITEMS_PER_ORDER 10
#define MAX_NAME_LENGTH 50
#define MAX_ORDER_ID 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int price;
} MenuItem;

typedef struct {
    int order_id;
    MenuItem items[MAX_ITEMS_PER_ORDER];
    int num_items;
    float total_price;
    bool is_paid;
} Order;

MenuItem menu[MAX_MENU_ITEMS];
Order orders[10];
int num_orders = 0;
int num_menu_items = 0;

void initialize_menu() {
    menu[num_menu_items].price = 5;
    strcpy(menu[num_menu_items].name, "Coffee");
    num_menu_items++;

    menu[num_menu_items].price = 7;
    strcpy(menu[num_menu_items].name, "Tea");
    num_menu_items++;

    menu[num_menu_items].price = 10;
    strcpy(menu[num_menu_items].name, "Smoothie");
    num_menu_items++;

    menu[num_menu_items].price = 8;
    strcpy(menu[num_menu_items].name, "Sandwich");
    num_menu_items++;

    menu[num_menu_items].price = 6;
    strcpy(menu[num_menu_items].name, "Muffin");
    num_menu_items++;
}

void place_order(int order_id) {
    Order *order = &orders[num_orders];
    order->order_id = order_id;
    order->num_items = 0;
    order->total_price = 0;

    printf("\nOrder Placed Successfully. Order ID: %d", order_id);

    for (int i = 0; i < MAX_ITEMS_PER_ORDER; i++) {
        printf("\nEnter Item Name (%d of %d): ", i + 1, MAX_ITEMS_PER_ORDER);
        char name[MAX_NAME_LENGTH];
        scanf("%s", name);

        for (int j = 0; j < num_menu_items; j++) {
            if (strcmp(menu[j].name, name) == 0) {
                order->items[i] = menu[j];
                order->total_price += menu[j].price;
                order->num_items++;
                break;
            }
        }
    }

    num_orders++;
}

void print_orders() {
    printf("\nOrders:\n");
    for (int i = 0; i < num_orders; i++) {
        printf("\nOrder ID: %d, Total Price: %.2f", orders[i].order_id, orders[i].total_price);
        for (int j = 0; j < orders[i].num_items; j++) {
            printf("\n\t%s", orders[i].items[j].name);
        }
    }
}

int main() {
    initialize_menu();

    int choice;
    do {
        printf("\n1. Place Order\n2. Print Orders\n3. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int order_id;
                printf("Enter Order ID: ");
                scanf("%d", &order_id);
                place_order(order_id);
                break;
            }
            case 2: {
                print_orders();
                break;
            }
            case 3: {
                exit(0);
            }
            default: {
                printf("Invalid choice!\n");
            }
        }
    } while (1);

    return 0;
}