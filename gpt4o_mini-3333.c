//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_DESCRIPTION 50

typedef struct {
    char description[MAX_DESCRIPTION];
    float amount;
} Expense;

void addExpense(Expense expenses[], int *count);
void displayExpenses(Expense expenses[], int count);
void saveExpenses(Expense expenses[], int count, const char *filename);
void loadExpenses(Expense expenses[], int *count, const char *filename);

int main() {
    Expense expenses[MAX_EXPENSES];
    int expenseCount = 0;
    int choice;
    const char *filename = "expenses.txt";

    loadExpenses(expenses, &expenseCount, filename);

    while (1) {
        printf("\n=== Expense Tracker ===\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Exit\n");
        printf("Choose an action: ");
        
        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid input. Please enter a number.\n");
            while(getchar() != '\n'); // clear input buffer
            continue; // re-show menu
        }

        switch (choice) {
            case 1:
                addExpense(expenses, &expenseCount);
                saveExpenses(expenses, expenseCount, filename);
                break;
            case 2:
                displayExpenses(expenses, expenseCount);
                break;
            case 3:
                printf("Exiting the program.\n");
                exit(0);
            default:
                fprintf(stderr, "Invalid selection. Please try again.\n");
        }
    }

    return 0;
}

void addExpense(Expense expenses[], int *count) {
    if (*count >= MAX_EXPENSES) {
        fprintf(stderr, "Maximum number of expenses reached. Cannot add more.\n");
        return;
    }

    printf("Enter description of expense: ");
    getchar(); // to consume the newline character from previous input
    fgets(expenses[*count].description, MAX_DESCRIPTION, stdin);
    expenses[*count].description[strcspn(expenses[*count].description, "\n")] = '\0'; // remove newline

    printf("Enter amount: ");
    while (scanf("%f", &expenses[*count].amount) != 1) {
        fprintf(stderr, "Invalid amount. Please enter a valid number.\n");
        while (getchar() != '\n'); // clear input buffer
    }

    (*count)++;
    printf("Expense added successfully!\n");
}

void displayExpenses(Expense expenses[], int count) {
    if (count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("\n=== List of Expenses ===\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s: $%.2f\n", i + 1, expenses[i].description, expenses[i].amount);
    }
}

void saveExpenses(Expense expenses[], int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s:%.2f\n", expenses[i].description, expenses[i].amount);
    }
    fclose(file);
}

void loadExpenses(Expense expenses[], int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return; // If the file doesn't exist, just start with zero expenses.
    }

    while (fscanf(file, "%49[^:]:%f\n", expenses[*count].description, &expenses[*count].amount) == 2) {
        (*count)++;
        if (*count >= MAX_EXPENSES) {
            break; // if max limit is reached
        }
    }
    fclose(file);
}