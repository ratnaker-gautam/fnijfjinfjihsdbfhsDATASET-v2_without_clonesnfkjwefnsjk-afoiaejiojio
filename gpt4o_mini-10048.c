//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_DESCRIPTION 50

typedef struct {
    char description[MAX_DESCRIPTION];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int count;
} ExpenseTracker;

void addExpense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_EXPENSES) {
        printf("Expense limit reached!\n");
        return;
    }

    Expense newExpense;
    printf("Enter expense description: ");
    fgets(newExpense.description, MAX_DESCRIPTION, stdin);
    newExpense.description[strcspn(newExpense.description, "\n")] = 0; // Remove newline

    printf("Enter expense amount: ");
    scanf("%f", &newExpense.amount);
    getchar(); // Clear the newline character from input buffer

    tracker->expenses[tracker->count++] = newExpense;
    printf("Expense added successfully!\n");
}

void viewExpenses(ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }

    printf("\n=== Expense Report ===\n");
    printf("%-30s | %-10s\n", "Description", "Amount");
    printf("-----------------------------\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%-30s | $%.2f\n", tracker->expenses[i].description, tracker->expenses[i].amount);
    }
    printf("-----------------------------\n");
}

void calculateTotal(ExpenseTracker *tracker) {
    float total = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        total += tracker->expenses[i].amount;
    }
    printf("Total expenses: $%.2f\n", total);
}

void saveExpenses(ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s,%.2f\n", tracker->expenses[i].description, tracker->expenses[i].amount);
    }
    fclose(file);
    printf("Expenses saved to 'expenses.txt' successfully!\n");
}

void loadExpenses(ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "r");
    if (file == NULL) {
        printf("No saved expenses found.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%f\n", tracker->expenses[tracker->count].description, &tracker->expenses[tracker->count].amount) == 2) {
        tracker->count++;
        if (tracker->count >= MAX_EXPENSES) {
            break;
        }
    }
    fclose(file);
    printf("Expenses loaded successfully!\n");
}

void clearExpenses(ExpenseTracker *tracker) {
    tracker->count = 0;
    printf("All expenses cleared!\n");
}

int main() {
    ExpenseTracker tracker = { .count = 0 };
    int choice;

    loadExpenses(&tracker);

    do {
        printf("\n=== Expense Tracker Menu ===\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Calculate Total Expense\n");
        printf("4. Save Expenses\n");
        printf("5. Load Expenses\n");
        printf("6. Clear All Expenses\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline character from input buffer

        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                viewExpenses(&tracker);
                break;
            case 3:
                calculateTotal(&tracker);
                break;
            case 4:
                saveExpenses(&tracker);
                break;
            case 5:
                loadExpenses(&tracker);
                break;
            case 6:
                clearExpenses(&tracker);
                break;
            case 0:
                printf("Exiting... Thank you for using the Expense Tracker!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}