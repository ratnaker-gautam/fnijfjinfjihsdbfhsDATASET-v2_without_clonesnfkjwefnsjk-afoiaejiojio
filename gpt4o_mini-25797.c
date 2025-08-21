//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORY_LENGTH 30
#define MAX_DESCRIPTION_LENGTH 50

typedef struct {
    char date[11];
    char category[MAX_CATEGORY_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int count;
} ExpenseTracker;

void initializeTracker(ExpenseTracker* tracker) {
    tracker->count = 0;
}

void addExpense(ExpenseTracker* tracker) {
    if (tracker->count >= MAX_EXPENSES) {
        printf("Expense limit reached! Cannot add more.\n");
        return;
    }
    Expense newExpense;

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%10s", newExpense.date);
    printf("Enter category: ");
    scanf("%29s", newExpense.category);
    printf("Enter description: ");
    scanf("%49s", newExpense.description);
    printf("Enter amount: ");
    scanf("%f", &newExpense.amount);

    tracker->expenses[tracker->count++] = newExpense;
    printf("Expense added!\n");
}

void displayExpenses(ExpenseTracker tracker) {
    if (tracker.count == 0) {
        printf("No expenses to display.\n");
        return;
    }
    printf("\n %-10s | %-30s | %-50s | %-10s\n", "Date", "Category", "Description", "Amount");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < tracker.count; i++) {
        printf(" %-10s | %-30s | %-50s | $%-9.2f\n", 
               tracker.expenses[i].date, 
               tracker.expenses[i].category, 
               tracker.expenses[i].description, 
               tracker.expenses[i].amount);
    }
    printf("---------------------------------------------------------------\n");
}

void totalExpenses(ExpenseTracker tracker) {
    float total = 0.0;
    for (int i = 0; i < tracker.count; i++) {
        total += tracker.expenses[i].amount;
    }
    printf("Total spent: $%.2f\n", total);
}

void saveExpensesToFile(ExpenseTracker tracker) {
    FILE *file = fopen("expenses.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < tracker.count; i++) {
        fprintf(file, "%s,%s,%s,%.2f\n", 
                tracker.expenses[i].date, 
                tracker.expenses[i].category, 
                tracker.expenses[i].description, 
                tracker.expenses[i].amount);
    }
    fclose(file);
    printf("Expenses saved to 'expenses.txt'.\n");
}

void loadExpensesFromFile(ExpenseTracker* tracker) {
    FILE *file = fopen("expenses.txt", "r");
    if (!file) {
        printf("Error opening file for reading.\n");
        return;
    }
    while (fscanf(file, "%10[^,],%29[^,],%49[^,],%f\n", 
                  tracker->expenses[tracker->count].date, 
                  tracker->expenses[tracker->count].category, 
                  tracker->expenses[tracker->count].description, 
                  &tracker->expenses[tracker->count].amount) == 4) {
        tracker->count++;
        if (tracker->count >= MAX_EXPENSES) break;
    }
    fclose(file);
    printf("Expenses loaded from 'expenses.txt'.\n");
}

int main() {
    ExpenseTracker tracker;
    initializeTracker(&tracker);
    loadExpensesFromFile(&tracker);

    int choice;
    do {
        printf("\n---- Expense Tracker ----\n");
        printf("1. Add Expense\n");
        printf("2. Display Expenses\n");
        printf("3. Total Expenses\n");
        printf("4. Save Expenses\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                displayExpenses(tracker);
                break;
            case 3:
                totalExpenses(tracker);
                break;
            case 4:
                saveExpensesToFile(tracker);
                break;
            case 0:
                printf("Exiting Expense Tracker. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}