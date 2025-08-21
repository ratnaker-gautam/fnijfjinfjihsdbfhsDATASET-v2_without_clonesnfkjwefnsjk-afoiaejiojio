//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_DESC_LENGTH 50

typedef struct {
    char description[MAX_DESC_LENGTH];
    float amount;
} Income;

typedef struct {
    char description[MAX_DESC_LENGTH];
    float amount;
} Expense;

typedef struct {
    Income incomes[MAX_ENTRIES];
    Expense expenses[MAX_ENTRIES];
    int incomeCount;
    int expenseCount;
    float savingsGoal;
    float totalIncome;
    float totalExpenses;
} FinancePlan;

void addIncome(FinancePlan *plan);
void addExpense(FinancePlan *plan);
void viewSummary(FinancePlan *plan);
void setSavingsGoal(FinancePlan *plan);
void clearBuffer();

int main() {
    FinancePlan myPlan = {{0}, {0}, 0, 0, 0.0f, 0.0f, 0.0f};
    int choice;

    while (1) {
        printf("\n=== Personal Finance Planner ===\n");
        printf("1. Add Income\n");
        printf("2. Add Expense\n");
        printf("3. View Summary\n");
        printf("4. Set Savings Goal\n");
        printf("5. Exit\n");
        printf("===============================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) {
            case 1:
                addIncome(&myPlan);
                break;
            case 2:
                addExpense(&myPlan);
                break;
            case 3:
                viewSummary(&myPlan);
                break;
            case 4:
                setSavingsGoal(&myPlan);
                break;
            case 5:
                printf("Exiting the application. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter a number between 1 and 5.\n");
        }
    }
    
    return 0;
}

void addIncome(FinancePlan *plan) {
    if (plan->incomeCount >= MAX_ENTRIES) {
        printf("Income entries limit reached!\n");
        return;
    }

    printf("Enter income description: ");
    fgets(plan->incomes[plan->incomeCount].description, MAX_DESC_LENGTH, stdin);
    plan->incomes[plan->incomeCount].description[strcspn(plan->incomes[plan->incomeCount].description, "\n")] = 0; // Remove newline
    printf("Enter income amount: ");
    scanf("%f", &plan->incomes[plan->incomeCount].amount);
    clearBuffer();

    plan->totalIncome += plan->incomes[plan->incomeCount].amount;
    plan->incomeCount++;
    printf("Income added successfully!\n");
}

void addExpense(FinancePlan *plan) {
    if (plan->expenseCount >= MAX_ENTRIES) {
        printf("Expense entries limit reached!\n");
        return;
    }

    printf("Enter expense description: ");
    fgets(plan->expenses[plan->expenseCount].description, MAX_DESC_LENGTH, stdin);
    plan->expenses[plan->expenseCount].description[strcspn(plan->expenses[plan->expenseCount].description, "\n")] = 0; // Remove newline
    printf("Enter expense amount: ");
    scanf("%f", &plan->expenses[plan->expenseCount].amount);
    clearBuffer();

    plan->totalExpenses += plan->expenses[plan->expenseCount].amount;
    plan->expenseCount++;
    printf("Expense added successfully!\n");
}

void viewSummary(FinancePlan *plan) {
    printf("\n=== Finance Summary ===\n");
    printf("Total Income: $%.2f\n", plan->totalIncome);
    printf("Total Expenses: $%.2f\n", plan->totalExpenses);
    printf("Net Savings: $%.2f\n", plan->totalIncome - plan->totalExpenses);

    if (plan->savingsGoal > 0) {
        printf("Savings Goal: $%.2f\n", plan->savingsGoal);
    } else {
        printf("Savings Goal: Not set\n");
    }

    printf("========================\n");
}

void setSavingsGoal(FinancePlan *plan) {
    printf("Enter your savings goal: ");
    scanf("%f", &plan->savingsGoal);
    clearBuffer();
    printf("Savings goal set to $%.2f\n", plan->savingsGoal);
}

void clearBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}