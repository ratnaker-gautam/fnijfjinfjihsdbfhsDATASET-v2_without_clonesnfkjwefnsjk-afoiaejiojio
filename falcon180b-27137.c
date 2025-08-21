//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUDGET 20

// Define the structure for the budget items
typedef struct {
    char name[20];
    float amount;
} BudgetItem;

// Define the structure for the budget plan
typedef struct {
    int numItems;
    BudgetItem items[MAX_BUDGET];
} BudgetPlan;

// Function to add a new item to the budget plan
void addItem(BudgetPlan* plan, char* name, float amount) {
    if (plan->numItems >= MAX_BUDGET) {
        printf("Error: Maximum budget items reached.\n");
        return;
    }

    strcpy(plan->items[plan->numItems].name, name);
    plan->items[plan->numItems].amount = amount;
    plan->numItems++;
}

// Function to display the budget plan
void displayPlan(BudgetPlan* plan) {
    printf("Budget Plan:\n");
    printf("-------------------\n");

    for (int i = 0; i < plan->numItems; i++) {
        printf("%s: $%.2f\n", plan->items[i].name, plan->items[i].amount);
    }

    printf("-------------------\n");
}

// Function to calculate the total budget
float calculateTotal(BudgetPlan* plan) {
    float total = 0.0;

    for (int i = 0; i < plan->numItems; i++) {
        total += plan->items[i].amount;
    }

    return total;
}

// Main function
int main() {
    BudgetPlan plan;
    plan.numItems = 0;

    addItem(&plan, "Rent", 500.0);
    addItem(&plan, "Utilities", 100.0);
    addItem(&plan, "Groceries", 200.0);
    addItem(&plan, "Entertainment", 100.0);
    addItem(&plan, "Savings", 200.0);

    displayPlan(&plan);
    printf("Total Budget: $%.2f\n", calculateTotal(&plan));

    return 0;
}