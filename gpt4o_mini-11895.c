//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_ENTRIES 100

typedef struct {
    char description[50];
    double amount;
} Entry;

typedef struct {
    Entry income[MAX_ENTRIES];
    Entry expenses[MAX_ENTRIES];
    int income_count;
    int expenses_count;
} FinanceTracker;

void add_income(FinanceTracker *tracker, const char *desc, double amt) {
    if (tracker->income_count < MAX_ENTRIES) {
        strncpy(tracker->income[tracker->income_count].description, desc, 50);
        tracker->income[tracker->income_count].amount = amt;
        tracker->income_count++;
    } else {
        printf("Income entries full!\n");
    }
}

void add_expense(FinanceTracker *tracker, const char *desc, double amt) {
    if (tracker->expenses_count < MAX_ENTRIES) {
        strncpy(tracker->expenses[tracker->expenses_count].description, desc, 50);
        tracker->expenses[tracker->expenses_count].amount = amt;
        tracker->expenses_count++;
    } else {
        printf("Expense entries full!\n");
    }
}

double total_income(const FinanceTracker *tracker) {
    double total = 0.0;
    for (int i = 0; i < tracker->income_count; i++) {
        total += tracker->income[i].amount;
    }
    return total;
}

double total_expenses(const FinanceTracker *tracker) {
    double total = 0.0;
    for (int i = 0; i < tracker->expenses_count; i++) {
        total += tracker->expenses[i].amount;
    }
    return total;
}

void display_summary(const FinanceTracker *tracker) {
    printf("\nPersonal Finance Summary:\n");
    printf("Total Income: $%.2f\n", total_income(tracker));
    printf("Total Expenses: $%.2f\n", total_expenses(tracker));
    printf("Net Savings: $%.2f\n", total_income(tracker) - total_expenses(tracker));
    printf("\nIncome Details:\n");
    for (int i = 0; i < tracker->income_count; i++) {
        printf("  %s: $%.2f\n", tracker->income[i].description, tracker->income[i].amount);
    }
    printf("\nExpense Details:\n");
    for (int i = 0; i < tracker->expenses_count; i++) {
        printf("  %s: $%.2f\n", tracker->expenses[i].description, tracker->expenses[i].amount);
    }
}

int main() {
    FinanceTracker tracker = {.income_count = 0, .expenses_count = 0};

    add_income(&tracker, "Salary", 5000.00);
    add_income(&tracker, "Freelancing", 1500.00);
    add_expense(&tracker, "Rent", 1200.00);
    add_expense(&tracker, "Groceries", 300.00);
    add_expense(&tracker, "Utilities", 150.00);
    
    display_summary(&tracker);
    
    // Add more entries for demonstration
    add_income(&tracker, "Stock Dividends", 200.00);
    add_expense(&tracker, "Transportation", 100.00);
    add_expense(&tracker, "Internet Bill", 50.00);

    display_summary(&tracker);

    return 0;
}