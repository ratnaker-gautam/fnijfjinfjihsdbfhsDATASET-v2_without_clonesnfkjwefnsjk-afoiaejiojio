//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char price[MAX_PRICE_LENGTH];
    int quantity;
} Item;

void add_item(Item *items, int *num_items) {
    printf("Enter item name: ");
    scanf("%s", items[*num_items].name);
    printf("Enter item price: ");
    scanf("%s", items[*num_items].price);
    printf("Enter item quantity: ");
    scanf("%d", &items[*num_items].quantity);
    (*num_items)++;
}

void display_items(Item *items, int num_items) {
    printf("Item\tPrice\tQuantity\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%s\t%d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

void calculate_total_cost(Item *items, int num_items, float *total_cost) {
    *total_cost = 0.0;
    for (int i = 0; i < num_items; i++) {
        *total_cost += (float)items[i].quantity * atof(items[i].price);
    }
}

int main() {
    Item items[MAX_ITEMS];
    int num_items = 0;

    printf("Welcome to the Cyberpunk Expense Tracker!\n");

    while (num_items < MAX_ITEMS) {
        printf("1. Add item\n2. Display items\n3. Calculate total cost\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_item(items, &num_items);
            break;
        case 2:
            display_items(items, num_items);
            break;
        case 3:
            float total_cost = 0.0;
            calculate_total_cost(items, num_items, &total_cost);
            printf("Total cost: $%.2f\n", total_cost);
            break;
        case 4:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}