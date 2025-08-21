//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 20

struct item {
    char name[MAX_NAME_LEN];
    float price;
};

struct order {
    int num_items;
    struct item items[MAX_ITEMS];
};

void add_item(struct order* order, char* name, float price) {
    int i;
    for (i = 0; i < order->num_items; i++) {
        if (strcmp(order->items[i].name, name) == 0) {
            printf("Item already exists.\n");
            return;
        }
    }
    strcpy(order->items[i].name, name);
    order->items[i].price = price;
    order->num_items++;
}

void remove_item(struct order* order, char* name) {
    int i;
    for (i = 0; i < order->num_items; i++) {
        if (strcmp(order->items[i].name, name) == 0) {
            memmove(&order->items[i], &order->items[i+1], sizeof(struct item) * (order->num_items - i - 1));
            order->num_items--;
            return;
        }
    }
    printf("Item not found.\n");
}

void display_items(struct order* order) {
    int i;
    for (i = 0; i < order->num_items; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
}

int main() {
    struct order order;
    order.num_items = 0;
    char choice;
    do {
        printf("Cafe Billing System\n");
        printf("1. Add item\n");
        printf("2. Remove item\n");
        printf("3. Display items\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);
        switch(choice) {
            case '1':
                char name[MAX_NAME_LEN];
                float price;
                printf("Enter item name: ");
                scanf("%s", name);
                printf("Enter item price: $");
                scanf("%f", &price);
                add_item(&order, name, price);
                break;
            case '2':
                char name_remove[MAX_NAME_LEN];
                printf("Enter item name to remove: ");
                scanf("%s", name_remove);
                remove_item(&order, name_remove);
                break;
            case '3':
                display_items(&order);
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while(choice!= '4');
    return 0;
}