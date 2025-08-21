//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define DESCRIPTION_LENGTH 50

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int count;
} ExpenseTracker;

// Function declarations
void addExpense(ExpenseTracker *tracker);
void viewExpenses(const ExpenseTracker *tracker);
void saveExpensesToFile(const ExpenseTracker *tracker);
void loadExpensesFromFile(ExpenseTracker *tracker);
void showMenu();

int main() {
    ExpenseTracker tracker;
    tracker.count = 0;

    loadExpensesFromFile(&tracker);

    int choice;
    while (1) {
        showMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                viewExpenses(&tracker);
                break;
            case 3:
                saveExpensesToFile(&tracker);
                printf("Expenses saved successfully.\n");
                break;
            case 4:
                printf("Exiting program...\n");
                saveExpensesToFile(&tracker);
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

void showMenu() {
    printf("\n----- Expense Tracker -----\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Save Expenses to File\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}

void addExpense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_EXPENSES) {
        printf("Maximum number of expenses reached.\n");
        return;
    }

    Expense newExpense;
    printf("Enter expense description: ");
    getchar(); // Clean up newline character left by previous input
    fgets(newExpense.description, DESCRIPTION_LENGTH, stdin);
    newExpense.description[strcspn(newExpense.description, "\n")] = 0; // remove newline

    printf("Enter expense amount: ");
    scanf("%f", &newExpense.amount);

    tracker->expenses[tracker->count++] = newExpense;
    printf("Expense added successfully.\n");
}

void viewExpenses(const ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }

    printf("\n----- Recorded Expenses -----\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%d. %s: $%.2f\n", i + 1, tracker->expenses[i].description, tracker->expenses[i].amount);
    }
}

void saveExpensesToFile(const ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Error opening file for saving expenses.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s,%.2f\n", tracker->expenses[i].description, tracker->expenses[i].amount);
    }
    fclose(file);
}

void loadExpensesFromFile(ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "r");
    if (file == NULL) {
        printf("No previous expense record found.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%f\n", tracker->expenses[tracker->count].description, &tracker->expenses[tracker->count].amount) == 2) {
        tracker->count++;
        if (tracker->count >= MAX_EXPENSES) {
            break;
        }
    }
    fclose(file);
    printf("Expenses loaded successfully.\n");
}