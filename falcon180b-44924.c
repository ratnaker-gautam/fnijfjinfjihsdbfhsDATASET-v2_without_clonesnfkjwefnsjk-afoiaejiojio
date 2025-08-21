//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_BUDGET_ITEMS 20
#define MAX_CATEGORY_NAME_LENGTH 20
#define MAX_BUDGET_ITEM_NAME_LENGTH 30
#define MAX_BUDGET_ITEM_AMOUNT_LENGTH 10

typedef struct {
    char category[MAX_CATEGORY_NAME_LENGTH];
    int num_items;
    struct {
        char name[MAX_BUDGET_ITEM_NAME_LENGTH];
        char amount[MAX_BUDGET_ITEM_AMOUNT_LENGTH];
    } items[MAX_BUDGET_ITEMS];
} budget_t;

budget_t budget;

void init_budget() {
    strcpy(budget.category, "Income");
    budget.num_items = 0;
}

void add_budget_item() {
    if (budget.num_items >= MAX_BUDGET_ITEMS) {
        printf("Error: Maximum number of budget items reached.\n");
        return;
    }

    char name[MAX_BUDGET_ITEM_NAME_LENGTH];
    char amount[MAX_BUDGET_ITEM_AMOUNT_LENGTH];

    printf("Enter budget item name: ");
    scanf("%s", name);

    printf("Enter budget item amount: ");
    scanf("%s", amount);

    strcpy(budget.items[budget.num_items].name, name);
    strcpy(budget.items[budget.num_items].amount, amount);

    budget.num_items++;
}

void display_budget() {
    printf("\n%s Budget:\n", budget.category);

    for (int i = 0; i < budget.num_items; i++) {
        printf("%s - %s\n", budget.items[i].name, budget.items[i].amount);
    }
}

int main() {
    init_budget();

    while (1) {
        printf("\n1. Add budget item\n2. Display budget\n3. Change budget category\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_budget_item();
                break;
            case 2:
                display_budget();
                break;
            case 3:
                printf("Enter new budget category: ");
                scanf("%s", budget.category);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}