//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: medieval
#include <stdio.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure for an expense
typedef struct {
    char name[50];
    float amount;
    int date;
} Expense;

// Define the structure for a budget plan
typedef struct {
    Expense expenses[MAX_EXPENSES];
    int numExpenses;
    float totalExpenses;
    float totalIncome;
    float balance;
} BudgetPlan;

// Function to initialize a budget plan
void initBudgetPlan(BudgetPlan* plan) {
    plan->numExpenses = 0;
    plan->totalExpenses = 0.0;
    plan->totalIncome = 0.0;
    plan->balance = 0.0;
}

// Function to add an expense to the budget plan
void addExpense(BudgetPlan* plan, char* name, float amount, int date) {
    if (plan->numExpenses >= MAX_EXPENSES) {
        printf("Error: Cannot add more than %d expenses.\n", MAX_EXPENSES);
        return;
    }

    plan->expenses[plan->numExpenses] = (Expense) {
       .name = name,
       .amount = amount,
       .date = date
    };

    plan->numExpenses++;
    plan->totalExpenses += amount;
}

// Function to add income to the budget plan
void addIncome(BudgetPlan* plan, float amount) {
    plan->totalIncome += amount;
    plan->balance = plan->totalIncome - plan->totalExpenses;
}

// Function to display the budget plan summary
void displaySummary(BudgetPlan* plan) {
    printf("Budget Plan Summary:\n");
    printf("---------------------\n");
    printf("Total Expenses: $%.2f\n", plan->totalExpenses);
    printf("Total Income: $%.2f\n", plan->totalIncome);
    printf("Balance: $%.2f\n", plan->balance);
}

// Function to display all expenses in the budget plan
void displayExpenses(BudgetPlan* plan) {
    printf("All Expenses:\n");
    printf("---------------------\n");

    for (int i = 0; i < plan->numExpenses; i++) {
        printf("%s - $%.2f (Date: %d)\n", plan->expenses[i].name, plan->expenses[i].amount, plan->expenses[i].date);
    }
}

int main() {
    // Initialize a budget plan
    BudgetPlan plan;
    initBudgetPlan(&plan);

    // Add expenses to the budget plan
    addExpense(&plan, "Rent", 1000.00, 1);
    addExpense(&plan, "Food", 200.00, 5);
    addExpense(&plan, "Clothing", 50.00, 10);
    addExpense(&plan, "Entertainment", 100.00, 15);

    // Add income to the budget plan
    addIncome(&plan, 3000.00);

    // Display the budget plan summary
    displaySummary(&plan);

    // Display all expenses in the budget plan
    displayExpenses(&plan);

    return 0;
}