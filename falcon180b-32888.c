//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct item {
    char name[50];
    float cost;
};

void add_item(struct item *items, int *num_items, char name[], float cost) {
    if (*num_items >= MAX_ITEMS) {
        printf("Error: maximum number of items reached.\n");
        return;
    }

    strcpy(items[*num_items].name, name);
    items[*num_items].cost = cost;

    (*num_items)++;
}

void display_items(struct item *items, int num_items) {
    printf("Items:\n");

    for (int i = 0; i < num_items; i++) {
        printf("%s - $%.2f\n", items[i].name, items[i].cost);
    }
}

int main() {
    struct item items[MAX_ITEMS];
    int num_items = 0;

    char choice;
    do {
        printf("Expense Tracker\n");
        printf("1. Add item\n2. Display items\n3. Exit\n");
        printf("Enter choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                char name[50];
                float cost;
                printf("Enter item name: ");
                scanf("%s", name);
                printf("Enter item cost: $");
                scanf("%f", &cost);
                add_item(items, &num_items, name, cost);
                break;

            case '2':
                display_items(items, num_items);
                break;

            case '3':
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= '3');

    return 0;
}