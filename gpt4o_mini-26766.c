//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_DESCRIPTION 100

typedef struct {
    char description[MAX_DESCRIPTION];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int expenseCount;
} ExpenseTracker;

// Function prototypes
void addExpense(ExpenseTracker *tracker);
void viewExpenses(const ExpenseTracker *tracker);
void deleteExpense(ExpenseTracker *tracker);
void displayMenu();

int main() {
    ExpenseTracker tracker;
    tracker.expenseCount = 0;
    int choice;

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                viewExpenses(&tracker);
                break;
            case 3:
                deleteExpense(&tracker);
                break;
            case 4:
                printf("Exiting the Expense Tracker. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n===== Expense Tracker =====\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Delete Expense\n");
    printf("4. Exit\n");
    printf("===========================\n");
}

void addExpense(ExpenseTracker *tracker) {
    if (tracker->expenseCount >= MAX_EXPENSES) {
        printf("Expense limit reached! Unable to add more expenses.\n");
        return;
    }

    printf("Enter expense description: ");
    getchar(); // Consume newline character left by previous input
    fgets(tracker->expenses[tracker->expenseCount].description, MAX_DESCRIPTION, stdin);
    tracker->expenses[tracker->expenseCount].description[strcspn(tracker->expenses[tracker->expenseCount].description, "\n")] = 0; // Remove newline
    printf("Enter expense amount: ");
    scanf("%f", &tracker->expenses[tracker->expenseCount].amount);
    
    tracker->expenseCount++;
    printf("Expense added successfully!\n");
}

void viewExpenses(const ExpenseTracker *tracker) {
    if (tracker->expenseCount == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("\n===== List of Expenses =====\n");
    float total = 0.0;
    for (int i = 0; i < tracker->expenseCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, tracker->expenses[i].description, tracker->expenses[i].amount);
        total += tracker->expenses[i].amount;
    }
    printf("============================\n");
    printf("Total Expenses: $%.2f\n", total);
}

void deleteExpense(ExpenseTracker *tracker) {
    if (tracker->expenseCount == 0) {
        printf("No expenses to delete.\n");
        return;
    }

    viewExpenses(tracker);
    int index;
    printf("Enter the expense number to delete: ");
    scanf("%d", &index);
    
    if (index < 1 || index > tracker->expenseCount) {
        printf("Invalid expense number.\n");
        return;
    }

    for (int i = index - 1; i < tracker->expenseCount - 1; i++) {
        tracker->expenses[i] = tracker->expenses[i + 1];
    }
    tracker->expenseCount--;
    printf("Expense deleted successfully!\n");
}