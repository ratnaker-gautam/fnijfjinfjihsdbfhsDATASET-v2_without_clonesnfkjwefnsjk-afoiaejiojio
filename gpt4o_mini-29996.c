//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 50

typedef struct {
    char description[MAX_LENGTH];
    float amount;
} Expense;

typedef struct {
    char description[MAX_LENGTH];
    float amount;
} Income;

typedef struct {
    Expense expenses[MAX_ENTRIES];
    Income incomes[MAX_ENTRIES];
    int expense_count;
    int income_count;
} PersonalFinance;

void initializeFinance(PersonalFinance *pf) {
    pf->expense_count = 0;
    pf->income_count = 0;
}

void addExpense(PersonalFinance *pf, const char *description, float amount) {
    if (pf->expense_count < MAX_ENTRIES) {
        Expense *e = &pf->expenses[pf->expense_count++];
        snprintf(e->description, MAX_LENGTH, "%s", description);
        e->amount = amount;
    } else {
        printf("Error: Maximum expense entries reached.\n");
    }
}

void addIncome(PersonalFinance *pf, const char *description, float amount) {
    if (pf->income_count < MAX_ENTRIES) {
        Income *i = &pf->incomes[pf->income_count++];
        snprintf(i->description, MAX_LENGTH, "%s", description);
        i->amount = amount;
    } else {
        printf("Error: Maximum income entries reached.\n");
    }
}

float calculateTotalExpenses(PersonalFinance *pf) {
    float total = 0.0;
    for (int i = 0; i < pf->expense_count; i++) {
        total += pf->expenses[i].amount;
    }
    return total;
}

float calculateTotalIncome(PersonalFinance *pf) {
    float total = 0.0;
    for (int i = 0; i < pf->income_count; i++) {
        total += pf->incomes[i].amount;
    }
    return total;
}

void displaySummary(PersonalFinance *pf) {
    float total_income = calculateTotalIncome(pf);
    float total_expenses = calculateTotalExpenses(pf);
    float balance = total_income - total_expenses;

    printf("Personal Finance Summary:\n");
    printf("Total Income: $%.2f\n", total_income);
    printf("Total Expenses: $%.2f\n", total_expenses);
    printf("Balance: $%.2f\n\n", balance);
}

void displayExpenses(PersonalFinance *pf) {
    printf("Expenses:\n");
    for (int i = 0; i < pf->expense_count; i++) {
        printf("%s: $%.2f\n", pf->expenses[i].description, pf->expenses[i].amount);
    }
    printf("\n");
}

void displayIncomes(PersonalFinance *pf) {
    printf("Incomes:\n");
    for (int i = 0; i < pf->income_count; i++) {
        printf("%s: $%.2f\n", pf->incomes[i].description, pf->incomes[i].amount);
    }
    printf("\n");
}

int main() {
    PersonalFinance pf;
    initializeFinance(&pf);

    addIncome(&pf, "Salary", 5000);
    addIncome(&pf, "Freelance Work", 1200);
    addExpense(&pf, "Rent", 1500);
    addExpense(&pf, "Groceries", 300);
    addExpense(&pf, "Utilities", 150);
    
    displayIncomes(&pf);
    displayExpenses(&pf);

    displaySummary(&pf);

    return 0;
}