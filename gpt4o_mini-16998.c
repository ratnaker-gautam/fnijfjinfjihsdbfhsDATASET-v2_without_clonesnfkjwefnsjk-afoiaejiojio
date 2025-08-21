//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORIES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} Expense;

typedef struct {
    char category[MAX_NAME_LENGTH];
    Expense expenses[MAX_EXPENSES];
    int expense_count;
} ExpenseCategory;

typedef struct {
    ExpenseCategory categories[MAX_CATEGORIES];
    int category_count;
    float budget;
} BudgetTracker;

void initializeBudgetTracker(BudgetTracker *tracker, float budget) {
    tracker->budget = budget;
    tracker->category_count = 0;
}

void addCategory(BudgetTracker *tracker, const char *category_name) {
    if (tracker->category_count < MAX_CATEGORIES) {
        strcpy(tracker->categories[tracker->category_count].category, category_name);
        tracker->categories[tracker->category_count].expense_count = 0;
        tracker->category_count++;
    } else {
        printf("Maximum categories reached. Cannot add more categories.\n");
    }
}

void addExpense(BudgetTracker *tracker, const char *category_name, const char *expense_name, float amount) {
    for (int i = 0; i < tracker->category_count; i++) {
        if (strcmp(tracker->categories[i].category, category_name) == 0) {
            if (tracker->categories[i].expense_count < MAX_EXPENSES) {
                strcpy(tracker->categories[i].expenses[tracker->categories[i].expense_count].name, expense_name);
                tracker->categories[i].expenses[tracker->categories[i].expense_count].amount = amount;
                tracker->categories[i].expense_count++;
            } else {
                printf("Maximum expenses reached for category: %s\n", category_name);
            }
            return;
        }
    }
    printf("Category not found. Please add the category first.\n");
}

void calculateTotalExpenses(BudgetTracker *tracker) {
    float total_expenses = 0.0;
    for (int i = 0; i < tracker->category_count; i++) {
        for (int j = 0; j < tracker->categories[i].expense_count; j++) {
            total_expenses += tracker->categories[i].expenses[j].amount;
        }
    }
    printf("Total Expenses: %.2f\n", total_expenses);

    if (total_expenses > tracker->budget) {
        printf("You are over your budget by: %.2f\n", total_expenses - tracker->budget);
    } else {
        printf("You are within your budget!\n");
    }
}

void displayCategories(BudgetTracker *tracker) {
    printf("Expense Categories:\n");
    for (int i = 0; i < tracker->category_count; i++) {
        printf("%s\n", tracker->categories[i].category);
    }
}

void displayExpenses(BudgetTracker *tracker, const char *category_name) {
    for (int i = 0; i < tracker->category_count; i++) {
        if (strcmp(tracker->categories[i].category, category_name) == 0) {
            printf("Expenses in category '%s':\n", category_name);
            for (int j = 0; j < tracker->categories[i].expense_count; j++) {
                printf("- %s: %.2f\n", tracker->categories[i].expenses[j].name, tracker->categories[i].expenses[j].amount);
            }
            return;
        }
    }
    printf("Category not found.\n");
}

int main() {
    BudgetTracker tracker;
    initializeBudgetTracker(&tracker, 500.00); // Set initial budget to $500

    addCategory(&tracker, "Groceries");
    addCategory(&tracker, "Utilities");
    addCategory(&tracker, "Entertainment");

    addExpense(&tracker, "Groceries", "Milk", 4.50);
    addExpense(&tracker, "Groceries", "Bread", 2.00);
    addExpense(&tracker, "Utilities", "Electricity Bill", 90.00);
    addExpense(&tracker, "Entertainment", "Movie Ticket", 12.00);
    
    displayCategories(&tracker);

    float amount;
    char category[MAX_NAME_LENGTH], expense[MAX_NAME_LENGTH];

    printf("Add a new expense (enter category, name, amount):\n");

    while (1) {
        printf("Category (or 'exit' to finish): ");
        scanf("%s", category);
        if (strcmp(category, "exit") == 0) break;
        
        printf("Expense Name: ");
        scanf("%s", expense);
        
        printf("Amount: ");
        scanf("%f", &amount);
        
        addExpense(&tracker, category, expense, amount);
    }

    calculateTotalExpenses(&tracker);
    
    printf("Enter a category to display expenses: ");
    scanf("%s", category);
    displayExpenses(&tracker, category);

    return 0;
}