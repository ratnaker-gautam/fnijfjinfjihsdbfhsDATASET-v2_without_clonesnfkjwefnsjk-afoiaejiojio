//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_DESC_LENGTH 50

typedef struct {
    char description[MAX_DESC_LENGTH];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_ENTRIES];
    int count;
} ExpenseTracker;

void initialize_tracker(ExpenseTracker *tracker) {
    tracker->count = 0;
}

void add_expense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_ENTRIES) {
        printf("Error: Expense tracker is full. Cannot add more expenses.\n");
        return;
    }

    Expense new_expense;
    printf("Enter description of expense: ");
    fgets(new_expense.description, MAX_DESC_LENGTH, stdin);
    new_expense.description[strcspn(new_expense.description, "\n")] = 0;  // Remove newline
    printf("Enter amount of expense: ");
    scanf("%f", &new_expense.amount);
    getchar();  // Clear the newline character from buffer

    tracker->expenses[tracker->count] = new_expense;
    tracker->count++;
    printf("Expense added successfully.\n");
}

void view_expenses(ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }

    printf("\nExpense List:\n");
    float total = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, tracker->expenses[i].description, tracker->expenses[i].amount);
        total += tracker->expenses[i].amount;
    }
    printf("Total Expenses: $%.2f\n", total);
}

void save_expenses(ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Error: Could not open file to save expenses.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s,$%.2f\n", tracker->expenses[i].description, tracker->expenses[i].amount);
    }

    fclose(file);
    printf("Expenses saved to expenses.txt\n");
}

void load_expenses(ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "r");
    if (file == NULL) {
        printf("No saved expenses found.\n");
        return;
    }

    while (fscanf(file, "%49[^,],$%f\n", tracker->expenses[tracker->count].description, &tracker->expenses[tracker->count].amount) != EOF) {
        tracker->count++;
        if (tracker->count >= MAX_ENTRIES) break;
    }

    fclose(file);
    printf("Expenses loaded from expenses.txt\n");
}

int main() {
    ExpenseTracker tracker;
    initialize_tracker(&tracker);
    load_expenses(&tracker);

    int choice;
    do {
        printf("\nExpense Tracker Menu:\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Save Expenses\n");
        printf("4. Quit\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        getchar();  // Clear the newline character from buffer

        switch (choice) {
            case 1:
                add_expense(&tracker);
                break;
            case 2:
                view_expenses(&tracker);
                break;
            case 3:
                save_expenses(&tracker);
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please select between 1 and 4.\n");
        }
    } while (choice != 4);

    return 0;
}