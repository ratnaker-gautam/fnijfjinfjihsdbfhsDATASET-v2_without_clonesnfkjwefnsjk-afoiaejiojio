//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUDGET_ITEMS 100
#define MAX_BUDGET_NAME_LENGTH 50
#define MAX_BUDGET_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_BUDGET_NAME_LENGTH];
    char amount[MAX_BUDGET_AMOUNT_LENGTH];
} budget_item_t;

int main() {
    int num_items;
    budget_item_t budget[MAX_BUDGET_ITEMS];

    // Initialize budget
    num_items = 0;
    for (int i = 0; i < MAX_BUDGET_ITEMS; i++) {
        strcpy(budget[i].name, "");
        strcpy(budget[i].amount, "0");
    }

    // Read in budget items
    printf("Enter the number of budget items: ");
    scanf("%d", &num_items);

    printf("Enter budget items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("Item %d:\n", i+1);
        printf("Name: ");
        scanf("%s", budget[i].name);
        printf("Amount: ");
        scanf("%s", budget[i].amount);
    }

    // Calculate total budget
    double total_budget = 0;
    for (int i = 0; i < num_items; i++) {
        total_budget += atof(budget[i].amount);
    }

    // Display budget
    printf("\nBudget:\n");
    printf("Total budget: $%.2f\n", total_budget);
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%.2f\n", budget[i].name, atof(budget[i].amount));
    }

    return 0;
}