//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define DESCRIPTION_LENGTH 50

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} ExpenseEntry;

typedef struct {
    ExpenseEntry entries[MAX_ENTRIES];
    int count;
} ExpenseTracker;

void addExpense(ExpenseTracker *tracker);
void viewExpenses(ExpenseTracker *tracker);
void calculateTotal(ExpenseTracker *tracker);
void saveExpensesToFile(ExpenseTracker *tracker, const char *filename);
void loadExpensesFromFile(ExpenseTracker *tracker, const char *filename);
void displayMenu();

int main() {
    ExpenseTracker tracker;
    tracker.count = 0;
    loadExpensesFromFile(&tracker, "expenses.txt");

    int choice;

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Clear the newline character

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
                saveExpensesToFile(&tracker, "expenses.txt");
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}

void addExpense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_ENTRIES) {
        printf("Expense tracker is full, cannot add more expenses.\n");
        return;
    }

    ExpenseEntry entry;
    printf("Enter expense description: ");
    fgets(entry.description, DESCRIPTION_LENGTH, stdin);
    entry.description[strcspn(entry.description, "\n")] = 0; // Remove newline
    printf("Enter expense amount: ");
    scanf("%f", &entry.amount);
    getchar();  // Clear the newline character

    tracker->entries[tracker->count] = entry;
    tracker->count++;
    printf("Expense added successfully!\n");
}

void viewExpenses(ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("Expense List:\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%d. %s: $%.2f\n", i + 1, tracker->entries[i].description, tracker->entries[i].amount);
    }
}

void calculateTotal(ExpenseTracker *tracker) {
    float total = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        total += tracker->entries[i].amount;
    }
    printf("Total expenses: $%.2f\n", total);
}

void saveExpensesToFile(ExpenseTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Could not open file for saving expenses.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s %.2f\n", tracker->entries[i].description, tracker->entries[i].amount);
    }
    fclose(file);
    printf("Expenses saved to %s successfully!\n", filename);
}

void loadExpensesFromFile(ExpenseTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file for loading expenses. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49[^\n] %f\n", tracker->entries[tracker->count].description, &tracker->entries[tracker->count].amount) == 2) {
        tracker->count++;
    }
    fclose(file);
    printf("Expenses loaded successfully!\n");
}

void displayMenu() {
    printf("\n=== Expense Tracker ===\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Calculate Total Expenses\n");
    printf("4. Save Expenses to File\n");
    printf("5. Exit\n");
}