//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define DESCRIPTION_LENGTH 100

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_ENTRIES];
    int count;
} ExpenseTracker;

void addExpense(ExpenseTracker *tracker);
void displayExpenses(const ExpenseTracker *tracker);
void saveToFile(const ExpenseTracker *tracker, const char *filename);
void loadFromFile(ExpenseTracker *tracker, const char *filename);
void displayMenu();

int main() {
    ExpenseTracker tracker = { .count = 0 };
    int choice;
    const char *filename = "expenses.txt";

    loadFromFile(&tracker, filename);

    do {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                displayExpenses(&tracker);
                break;
            case 3:
                saveToFile(&tracker, filename);
                printf("Expenses saved to %s\n", filename);
                break;
            case 4:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
        printf("\n");
    } while (choice != 4);

    return 0;
}

void addExpense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_ENTRIES) {
        printf("Expense tracker is full. Cannot add more expenses.\n");
        return;
    }

    Expense newExpense;
    printf("Enter expense description: ");
    fgets(newExpense.description, DESCRIPTION_LENGTH, stdin);
    newExpense.description[strcspn(newExpense.description, "\n")] = 0; // Remove newline

    printf("Enter expense amount: ");
    scanf("%f", &newExpense.amount);
    getchar(); // To consume the newline character

    tracker->expenses[tracker->count++] = newExpense;
    printf("Expense added successfully.\n");
}

void displayExpenses(const ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    
    printf("----- Expenses -----\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%d: %s - $%.2f\n", i + 1, tracker->expenses[i].description, tracker->expenses[i].amount);
    }
    printf("--------------------\n");
}

void saveToFile(const ExpenseTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s;%.2f\n", tracker->expenses[i].description, tracker->expenses[i].amount);
    }

    fclose(file);
}

void loadFromFile(ExpenseTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No existing expenses found, starting fresh.\n");
        return;
    }

    while (fscanf(file, "%99[^;];%f\n", tracker->expenses[tracker->count].description, &tracker->expenses[tracker->count].amount) == 2) {
        tracker->count++;
        if (tracker->count >= MAX_ENTRIES) break; // Prevent overflow
    }

    fclose(file);
}

void displayMenu() {
    printf("----- Expense Tracker -----\n");
    printf("1. Add Expense\n");
    printf("2. Display Expenses\n");
    printf("3. Save Expenses to File\n");
    printf("4. Exit\n");
    printf("---------------------------\n");
}