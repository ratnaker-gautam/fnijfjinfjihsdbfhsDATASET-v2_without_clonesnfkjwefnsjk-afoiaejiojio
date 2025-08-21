//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char name[50];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_ENTRIES];
    int count;
    float total_income;
} FinanceManager;

void initialize(FinanceManager *fm) {
    fm->count = 0;
    fm->total_income = 0.0;
}

void add_income(FinanceManager *fm, float income) {
    fm->total_income += income;
    printf("Oh, sweet fortune! Income of %.2f has been added!\n", income);
}

void add_expense(FinanceManager *fm, const char *name, float amount) {
    if (fm->count < MAX_ENTRIES) {
        strcpy(fm->expenses[fm->count].name, name);
        fm->expenses[fm->count].amount = amount;
        fm->count++;

        printf("Yet, alas! An expense of %.2f for '%s' hath been recorded.\n", amount, name);
    } else {
        printf("No more entries can be penned in this ledger of woe.\n");
    }
}

float calculate_balance(FinanceManager *fm) {
    float total_expenses = 0.0;
    for (int i = 0; i < fm->count; i++) {
        total_expenses += fm->expenses[i].amount;
    }
    return fm->total_income - total_expenses;
}

void display_summary(FinanceManager *fm) {
    printf("\nAlas, here lies the summary of our finances, dear friend:\n");
    printf("Total Income: %.2f\n", fm->total_income);
    printf("Expenses:\n");
    
    for (int i = 0; i < fm->count; i++) {
        printf("- %s: %.2f\n", fm->expenses[i].name, fm->expenses[i].amount);
    }
    
    float balance = calculate_balance(fm);
    printf("Balance: %.2f\n", balance);
    
    if (balance < 0) {
        printf("Oh cruel fate! We find ourselves in the depths of despair.\n");
    } else {
        printf("Rejoice! The balance shines bright like the stars above.\n");
    }
}

int main() {
    FinanceManager fm;
    initialize(&fm);

    add_income(&fm, 5000.00); // Income from the realm of work
    add_expense(&fm, "Rent", 1500.00); // The cost of shelter
    add_expense(&fm, "Food", 800.00); // Nourishment for the body
    add_expense(&fm, "Friendship Outing", 300.00); // The joy of companionship
    add_expense(&fm, "Utilities", 200.00); // The spark of life
    add_expense(&fm, "Transportation", 150.00); // Travel across the land

    display_summary(&fm);

    // A solemn farewell
    printf("\nThus, we close this ledger, dear friend,\nAnd may our fortunes ever blend!\n");

    return 0;
}