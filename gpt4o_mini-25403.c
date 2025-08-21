//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_DESCRIPTION_LEN 50

typedef struct {
    char description[MAX_DESCRIPTION_LEN];
    float amount;
    char category[MAX_DESCRIPTION_LEN];
} ExpenseEntry;

typedef struct {
    ExpenseEntry entries[MAX_ENTRIES];
    int count;
} ExpenseTracker;

void initializeTracker(ExpenseTracker *tracker) {
    tracker->count = 0;
}

void addExpense(ExpenseTracker *tracker, const char *description, float amount, const char *category) {
    if (tracker->count >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }
    strncpy(tracker->entries[tracker->count].description, description, MAX_DESCRIPTION_LEN);
    tracker->entries[tracker->count].amount = amount;
    strncpy(tracker->entries[tracker->count].category, category, MAX_DESCRIPTION_LEN);
    tracker->count++;
}

void displayExpenses(const ExpenseTracker *tracker) {
    printf("\nExpense Report:\n");
    printf("-----------------------------------\n");
    printf("| %-25s | %-10s | %-10s |\n", "Description", "Amount", "Category");
    printf("-----------------------------------\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("| %-25s | $%-9.2f | %-10s |\n", 
                tracker->entries[i].description, 
                tracker->entries[i].amount, 
                tracker->entries[i].category);
    }
    printf("-----------------------------------\n");
}

float calculateTotal(const ExpenseTracker *tracker) {
    float total = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        total += tracker->entries[i].amount;
    }
    return total;
}

void sortExpensesByAmount(ExpenseTracker *tracker) {
    for (int i = 0; i < tracker->count - 1; i++) {
        for (int j = i + 1; j < tracker->count; j++) {
            if (tracker->entries[i].amount > tracker->entries[j].amount) {
                ExpenseEntry temp = tracker->entries[i];
                tracker->entries[i] = tracker->entries[j];
                tracker->entries[j] = temp;
            }
        }
    }
}

void filterExpensesByCategory(const ExpenseTracker *tracker, const char *category) {
    printf("\nFiltered Expenses for Category: %s\n", category);
    printf("-----------------------------------\n");
    printf("| %-25s | %-10s | %-10s |\n", "Description", "Amount", "Category");
    printf("-----------------------------------\n");
    for (int i = 0; i < tracker->count; i++) {
        if (strcmp(tracker->entries[i].category, category) == 0) {
            printf("| %-25s | $%-9.2f | %-10s |\n", 
                    tracker->entries[i].description, 
                    tracker->entries[i].amount,
                    tracker->entries[i].category);
        }
    }
    printf("-----------------------------------\n");
}

int main() {
    ExpenseTracker tracker;
    initializeTracker(&tracker);
    
    addExpense(&tracker, "Lunch", 15.75, "Food");
    addExpense(&tracker, "Uber Ride", 25.50, "Transportation");
    addExpense(&tracker, "Groceries", 50.00, "Food");
    addExpense(&tracker, "Stationery", 10.00, "Miscellaneous");
    addExpense(&tracker, "Monthly Subscription", 12.99, "Utilities");
    
    displayExpenses(&tracker);
    
    float total = calculateTotal(&tracker);
    printf("\nTotal Expenses: $%.2f\n", total);
    
    sortExpensesByAmount(&tracker);
    printf("\nExpenses Sorted by Amount:\n");
    displayExpenses(&tracker);
    
    char categoryToFilter[MAX_DESCRIPTION_LEN];
    printf("\nEnter category to filter by: ");
    fgets(categoryToFilter, MAX_DESCRIPTION_LEN, stdin);
    categoryToFilter[strcspn(categoryToFilter, "\n")] = 0;  // Remove newline character
    filterExpensesByCategory(&tracker, categoryToFilter);
    
    return 0;
}