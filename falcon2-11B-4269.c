//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 50
#define MAX_AMT_LEN 10
#define MAX_INCOME_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char amount[MAX_AMT_LEN];
    char income[MAX_INCOME_LEN];
} Budget;

typedef struct {
    Budget budgets[10];
    int num_budgets;
} FinancePlanner;

FinancePlanner createFinancePlanner() {
    FinancePlanner planner;
    planner.num_budgets = 0;
    return planner;
}

int addBudget(FinancePlanner *planner, const char *name, const char *amount, const char *income) {
    if (planner->num_budgets >= 10) {
        printf("Too many budgets already added. Cannot add more.\n");
        return -1;
    }

    Budget new_budget;
    strncpy(new_budget.name, name, MAX_NAME_LEN - 1);
    strncpy(new_budget.amount, amount, MAX_AMT_LEN - 1);
    strncpy(new_budget.income, income, MAX_INCOME_LEN - 1);

    planner->budgets[planner->num_budgets++] = new_budget;

    printf("Budget added successfully.\n");
    return 0;
}

void listBudgets(FinancePlanner *planner) {
    int i;
    printf("Budget Name\t\tAmount\t\tIncome\n");
    printf("---------------------------------------------------------------------\n");

    for (i = 0; i < planner->num_budgets; i++) {
        printf("%-50s\t\t%s\t\t%s\n", planner->budgets[i].name, planner->budgets[i].amount, planner->budgets[i].income);
    }
}

int deleteBudget(FinancePlanner *planner, int index) {
    if (index < 0 || index >= planner->num_budgets) {
        printf("Invalid budget index. Cannot delete.\n");
        return -1;
    }

    memmove(planner->budgets + index, planner->budgets + index + 1, (planner->num_budgets - index) * sizeof(Budget));
    planner->num_budgets--;

    printf("Budget deleted successfully.\n");
    return 0;
}

int main() {
    FinancePlanner planner = createFinancePlanner();

    addBudget(&planner, "Food", "200", "4000");
    addBudget(&planner, "Rent", "1000", "5000");
    addBudget(&planner, "Utilities", "150", "3000");
    addBudget(&planner, "Transportation", "500", "6000");
    addBudget(&planner, "Entertainment", "100", "2000");
    addBudget(&planner, "Clothing", "200", "3000");
    addBudget(&planner, "Healthcare", "250", "4000");
    addBudget(&planner, "Savings", "300", "5000");
    addBudget(&planner, "Miscellaneous", "150", "2000");
    addBudget(&planner, "Debt", "100", "5000");

    listBudgets(&planner);

    deleteBudget(&planner, 4);
    deleteBudget(&planner, 1);

    listBudgets(&planner);

    return 0;
}