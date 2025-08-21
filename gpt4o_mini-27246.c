//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define DESCRIPTION_LENGTH 100

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int count;
} ExpenseTracker;

// Function Prototypes
void addExpense(ExpenseTracker* tracker);
void viewExpenses(const ExpenseTracker* tracker);
void deleteExpense(ExpenseTracker* tracker);
void displayMenu();
void clearInputBuffer();
void saveExpensesToFile(const ExpenseTracker* tracker);
void loadExpensesFromFile(ExpenseTracker* tracker);

int main() {
    ExpenseTracker tracker = { .count = 0 };
    loadExpensesFromFile(&tracker);

    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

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
                saveExpensesToFile(&tracker);
                printf("Expenses saved to file.\n");
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please select again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}

void displayMenu() {
    printf("\n--- Expense Tracker Menu ---\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Delete Expense\n");
    printf("4. Save Expenses\n");
    printf("5. Exit\n");
}

void clearInputBuffer() {
    while (getchar() != '\n');
}

void addExpense(ExpenseTracker* tracker) {
    if (tracker->count >= MAX_EXPENSES) {
        printf("Expense limit reached, cannot add more expenses.\n");
        return;
    }

    Expense newExpense;
    printf("Enter expense description: ");
    fgets(newExpense.description, DESCRIPTION_LENGTH, stdin);
    newExpense.description[strcspn(newExpense.description, "\n")] = '\0'; // remove newline char

    printf("Enter expense amount: ");
    scanf("%f", &newExpense.amount);
    clearInputBuffer();

    tracker->expenses[tracker->count] = newExpense;
    tracker->count++;
    printf("Expense added successfully!\n");
}

void viewExpenses(const ExpenseTracker* tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("\n--- List of Expenses ---\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, tracker->expenses[i].description, tracker->expenses[i].amount);
    }
}

void deleteExpense(ExpenseTracker* tracker) {
    if (tracker->count == 0) {
        printf("No expenses to delete.\n");
        return;
    }
  
    int index;
    printf("Enter the expense number to delete: ");
    scanf("%d", &index);
    clearInputBuffer();

    if (index < 1 || index > tracker->count) {
        printf("Invalid expense number.\n");
        return;
    }

    for (int i = index - 1; i < tracker->count - 1; i++) {
        tracker->expenses[i] = tracker->expenses[i + 1];
    }
    
    tracker->count--;
    printf("Expense deleted successfully!\n");
}

void saveExpensesToFile(const ExpenseTracker* tracker) {
    FILE* file = fopen("expenses.txt", "w");
    if (file == NULL) {
        perror("Unable to open file");
        return;
    }
  
    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s|%.2f\n", tracker->expenses[i].description, tracker->expenses[i].amount);
    }

    fclose(file);
}

void loadExpensesFromFile(ExpenseTracker* tracker) {
    FILE* file = fopen("expenses.txt", "r");
    if (file == NULL) {
        return; // No file to load; user may not have expenses yet
    }

    while (fgets(tracker->expenses[tracker->count].description, DESCRIPTION_LENGTH, file) != NULL) {
        char* token = strtok(tracker->expenses[tracker->count].description, "|");
        if (token != NULL) {
            strncpy(tracker->expenses[tracker->count].description, token, DESCRIPTION_LENGTH);
            token = strtok(NULL, "\n");
            if (token != NULL) {
                tracker->expenses[tracker->count].amount = atof(token);
                tracker->count++;
            }
        }
    }

    fclose(file);
}