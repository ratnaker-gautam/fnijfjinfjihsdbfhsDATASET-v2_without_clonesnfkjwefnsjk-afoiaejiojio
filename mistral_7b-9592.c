//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LEN 30
#define MAX_PRICE 10.0

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} Item;

Item items[MAX_ITEMS];
int num_items = 0;

void print_menu() {
    system("clear");
    printf("\033[1;1H"); // Move cursor to the home position
    printf("--------------------------------------\n");
    printf("| %-20s | %-10s |\n", "Item", "Price");
    printf("--------------------------------------\n");

    for (int i = 0; i < num_items; ++i) {
        printf("| %-20s | %-10.2f |\n", items[i].name, items[i].price);
    }

    printf("--------------------------------------\n");
    printf("| Press Enter to order or 'q' to quit.|\n");
}

void add_item(const char *name, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Maximum number of items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items++].price = price;
}

int main() {
    add_item("Cappuccino", 3.50);
    add_item("Latte", 4.25);
    add_item("Espresso", 2.50);

    while (num_items) {
        print_menu();
        char choice[MAX_NAME_LEN];

        scanf("%s", choice);

        if (strcmp(choice, "q") == 0) {
            break;
        }

        for (int i = 0; i < num_items; ++i) {
            if (strcmp(choice, items[i].name) == 0) {
                printf("You ordered %s for %.2f.\n", items[i].name, items[i].price);
                num_items--;
                break;
            }
        }
    }

    printf("Thank you for visiting our cafe!\n");

    return 0;
}