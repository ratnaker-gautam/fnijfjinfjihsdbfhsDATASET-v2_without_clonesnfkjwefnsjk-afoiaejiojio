//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_ITEM_NAME_LEN 50
#define MAX_ITEM_PRICE 1000

struct item {
    char name[MAX_ITEM_NAME_LEN];
    int price;
};

struct item items[MAX_ITEMS];
int num_items = 0;

void add_item(char* name, int price) {
    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    num_items++;
}

void print_menu() {
    printf("Menu:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - $%d\n", i+1, items[i].name, items[i].price);
    }
}

void take_order() {
    int order[MAX_ITEMS];
    int num_orders = 0;

    printf("Enter the items you want to order (separated by spaces): ");
    char input[1000];
    fgets(input, 1000, stdin);

    char* token = strtok(input, " ");
    while (token!= NULL) {
        int item_index = -1;
        for (int i = 0; i < num_items; i++) {
            if (strcmp(token, items[i].name) == 0) {
                item_index = i;
                break;
            }
        }

        if (item_index == -1) {
            printf("Invalid item: %s\n", token);
        } else {
            order[num_orders] = item_index;
            num_orders++;
        }

        token = strtok(NULL, " ");
    }

    printf("Your order:\n");
    for (int i = 0; i < num_orders; i++) {
        printf("%d. %s - $%d\n", order[i]+1, items[order[i]].name, items[order[i]].price);
    }

    int total_price = 0;
    for (int i = 0; i < num_orders; i++) {
        total_price += items[order[i]].price;
    }

    printf("Total price: $%d\n", total_price);
}

int main() {
    add_item("Coffee", 3);
    add_item("Tea", 2);
    add_item("Cake", 5);

    int choice;
    while (1) {
        printf("1. View menu\n2. Place order\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                print_menu();
                break;
            case 2:
                take_order();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}