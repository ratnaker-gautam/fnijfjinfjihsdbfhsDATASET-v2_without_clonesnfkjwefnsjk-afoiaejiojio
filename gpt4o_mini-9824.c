//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_DESCRIPTION 50

typedef struct {
    char description[MAX_DESCRIPTION];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_ENTRIES];
    int count;
} ExpenseTracker;

void addExpense(ExpenseTracker *tracker, const char *description, float amount) {
    if (tracker->count < MAX_ENTRIES) {
        strncpy(tracker->expenses[tracker->count].description, description, MAX_DESCRIPTION);
        tracker->expenses[tracker->count].amount = amount;
        tracker->count++;
        printf("Expense added: %s - %.2f\n", description, amount);
    } else {
        printf("Expense limit reached. Cannot add more expenses.\n");
    }
}

void viewExpenses(const ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    printf("\nRecorded Expenses:\n");
    float total = 0;
    for (int i = 0; i < tracker->count; i++) {
        printf("%d: %s - %.2f\n", i + 1, tracker->expenses[i].description, tracker->expenses[i].amount);
        total += tracker->expenses[i].amount;
    }
    printf("Total: %.2f\n\n", total);
}

void saveExpensesToFile(const ExpenseTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file to save expenses.\n");
        return;
    }
    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s:%.2f\n", tracker->expenses[i].description, tracker->expenses[i].amount);
    }
    fclose(file);
    printf("Expenses saved to %s.\n", filename);
}

void loadExpensesFromFile(ExpenseTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file to load expenses.\n");
        return;
    }
    
    tracker->count = 0;
    while (fscanf(file, "%49[^:]:%f\n", tracker->expenses[tracker->count].description, &tracker->expenses[tracker->count].amount) != EOF) {
        tracker->count++;
        if (tracker->count >= MAX_ENTRIES) {
            printf("Loaded expenses up to limit. Some might be skipped!\n");
            break;
        }
    }
    fclose(file);
    printf("Expenses loaded from %s.\n", filename);
}

void displayMenu() {
    printf("\nExpense Tracker Menu:\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Save Expenses to File\n");
    printf("4. Load Expenses from File\n");
    printf("5. Exit\n");
}

int main() {
    ExpenseTracker tracker;
    tracker.count = 0;

    int choice;
    char description[MAX_DESCRIPTION];
    float amount;
    char filename[100] = "expenses.txt";

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter description: ");
                getchar(); // consume newline
                fgets(description, MAX_DESCRIPTION, stdin);
                description[strcspn(description, "\n")] = 0; // remove newline
                printf("Enter amount: ");
                scanf("%f", &amount);
                addExpense(&tracker, description, amount);
                break;
            case 2:
                viewExpenses(&tracker);
                break;
            case 3:
                saveExpensesToFile(&tracker, filename);
                break;
            case 4:
                loadExpensesFromFile(&tracker, filename);
                break;
            case 5:
                printf("Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}