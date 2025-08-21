//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUDGET_ITEMS 50

struct budget_item {
    char name[50];
    float amount;
    int frequency; // 1 for monthly, 2 for weekly
};

struct budget_plan {
    int num_items;
    struct budget_item items[MAX_BUDGET_ITEMS];
};

void add_budget_item(struct budget_plan *plan, char *name, float amount, int frequency) {
    if (plan->num_items >= MAX_BUDGET_ITEMS) {
        printf("Error: Maximum number of budget items reached.\n");
        return;
    }

    strcpy(plan->items[plan->num_items].name, name);
    plan->items[plan->num_items].amount = amount;
    plan->items[plan->num_items].frequency = frequency;

    plan->num_items++;
}

void print_budget_plan(struct budget_plan *plan) {
    printf("Budget Plan:\n");
    printf("--------------------\n");

    for (int i = 0; i < plan->num_items; i++) {
        printf("%s - $%.2f - %d\n", plan->items[i].name, plan->items[i].amount, plan->items[i].frequency);
    }
}

int main() {
    struct budget_plan plan;
    plan.num_items = 0;

    add_budget_item(&plan, "Rent", 1000.00, 1);
    add_budget_item(&plan, "Utilities", 150.00, 1);
    add_budget_item(&plan, "Internet", 75.00, 1);
    add_budget_item(&plan, "Groceries", 400.00, 4);
    add_budget_item(&plan, "Entertainment", 200.00, 1);

    print_budget_plan(&plan);

    return 0;
}