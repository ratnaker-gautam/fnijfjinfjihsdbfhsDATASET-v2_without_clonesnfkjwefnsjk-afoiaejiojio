//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUDGET_ITEMS 100
#define MAX_CHAR 100

struct budgetItem {
    char name[MAX_CHAR];
    float amount;
};

void readBudgetItems(struct budgetItem budgetItems[], int n) {
    printf("Enter %d budget items:\n", n);
    for (int i = 0; i < n; i++) {
        printf("Name of budget item %d: ", i + 1);
        scanf("%s", budgetItems[i].name);
        printf("Amount of budget item %d: ", i + 1);
        scanf("%f", &budgetItems[i].amount);
    }
}

void printBudgetItems(struct budgetItem budgetItems[], int n) {
    printf("Budget Items:\n");
    for (int i = 0; i < n; i++) {
        printf("%s: %.2f\n", budgetItems[i].name, budgetItems[i].amount);
    }
}

int main() {
    int n;
    printf("Enter the number of budget items: ");
    scanf("%d", &n);
    struct budgetItem budgetItems[n];

    readBudgetItems(budgetItems, n);
    printBudgetItems(budgetItems, n);

    float totalIncome = 0, totalExpenses = 0;
    printf("\nEnter your monthly income: ");
    scanf("%f", &totalIncome);

    int numExpenses;
    printf("Enter the number of expenses: ");
    scanf("%d", &numExpenses);
    struct budgetItem expenses[numExpenses];

    readBudgetItems(expenses, numExpenses);
    printBudgetItems(expenses, numExpenses);

    printf("\nEnter the amount spent on each expense:\n");
    for (int i = 0; i < numExpenses; i++) {
        printf("Amount spent on %s: ", expenses[i].name);
        scanf("%f", &expenses[i].amount);
        totalExpenses += expenses[i].amount;
    }

    float remainingIncome = totalIncome - totalExpenses;

    if (remainingIncome >= 0) {
        printf("\nYou have %.2f remaining in your budget.\n", remainingIncome);
    } else {
        printf("\nYou are over budget by %.2f.\n", -remainingIncome);
    }

    return 0;
}