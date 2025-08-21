//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_CATEGORY_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char category[MAX_CATEGORY_LEN];
    double amount;
} item_t;

void add_item(item_t* items, int* num_items) {
    if (*num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached!\n");
        return;
    }

    printf("Enter item name: ");
    scanf("%s", items[*num_items].name);

    printf("Enter item category: ");
    scanf("%s", items[*num_items].category);

    printf("Enter item amount: ");
    scanf("%lf", &items[*num_items].amount);

    (*num_items)++;
}

void print_items(item_t* items, int num_items) {
    printf("Item\tCategory\tAmount\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%s\t%.2lf\n", items[i].name, items[i].category, items[i].amount);
    }
}

void calculate_total(item_t* items, int num_items, double* total) {
    *total = 0;
    for (int i = 0; i < num_items; i++) {
        *total += items[i].amount;
    }
}

int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;

    printf("Welcome to Personal Finance Planner!\n");

    while (1) {
        printf("\n");
        printf("1. Add item\n");
        printf("2. Print items\n");
        printf("3. Calculate total\n");
        printf("4. Exit\n");
        printf("\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_item(items, &num_items);
                break;
            case 2:
                print_items(items, num_items);
                break;
            case 3:
                double total = 0;
                calculate_total(items, num_items, &total);
                printf("Total: $%.2lf\n", total);
                break;
            case 4:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}