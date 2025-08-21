//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define DESCRIPTION_LENGTH 50

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} Expense;

void addExpense(Expense expenses[], int *count);
void viewExpenses(Expense expenses[], int count);
void viewTotalExpense(Expense expenses[], int count);
void saveExpensesToFile(Expense expenses[], int count, const char *filename);
void loadExpensesFromFile(Expense expenses[], int *count, const char *filename);

int main() {
    Expense expenses[MAX_EXPENSES];
    int count = 0;
    int choice;
    const char *filename = "expenses.txt";

    loadExpensesFromFile(expenses, &count, filename);

    do {
        printf("\n=== Expense Tracker ===\n");
        printf("1. Add Expense\n");
        printf("2. View All Expenses\n");
        printf("3. View Total Expenses\n");
        printf("4. Save Expenses\n");
        printf("5. Load Expenses\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (count < MAX_EXPENSES) {
                    addExpense(expenses, &count);
                } else {
                    printf("Expense list is full!\n");
                }
                break;
            case 2:
                viewExpenses(expenses, count);
                break;
            case 3:
                viewTotalExpense(expenses, count);
                break;
            case 4:
                saveExpensesToFile(expenses, count, filename);
                break;
            case 5:
                loadExpensesFromFile(expenses, &count, filename);
                break;
            case 0:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void addExpense(Expense expenses[], int *count) {
    Expense newExpense;
    printf("Enter expense description: ");
    getchar(); // consume newline left by scanf
    fgets(newExpense.description, DESCRIPTION_LENGTH, stdin);
    newExpense.description[strcspn(newExpense.description, "\n")] = 0; // remove newline
    printf("Enter expense amount: ");
    scanf("%f", &newExpense.amount);

    expenses[*count] = newExpense;
    (*count)++;
    printf("Expense added successfully!\n");
}

void viewExpenses(Expense expenses[], int count) {
    if (count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }
    printf("\n--- Expenses ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s: $%.2f\n", i + 1, expenses[i].description, expenses[i].amount);
    }
}

void viewTotalExpense(Expense expenses[], int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += expenses[i].amount;
    }
    printf("Total Expenses: $%.2f\n", total);
}

void saveExpensesToFile(Expense expenses[], int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %.2f\n", expenses[i].description, expenses[i].amount);
    }
    fclose(file);
    printf("Expenses saved to %s\n", filename);
}

void loadExpensesFromFile(Expense expenses[], int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("No saved expenses found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49s %f", expenses[*count].description, &expenses[*count].amount) != EOF) {
        (*count)++;
    }
    fclose(file);
    printf("Expenses loaded from %s\n", filename);
}