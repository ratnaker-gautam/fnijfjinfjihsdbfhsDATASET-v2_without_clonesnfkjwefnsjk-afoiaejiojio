//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define FILENAME "expenses.txt"

typedef struct {
    char description[50];
    float amount;
    char date[11]; // format: YYYY-MM-DD
} Expense;

void addExpense(Expense expenses[], int *count);
void viewExpenses(Expense expenses[], int count);
void deleteExpense(Expense expenses[], int *count);
void saveExpenses(Expense expenses[], int count);
void loadExpenses(Expense expenses[], int *count);

int main() {
    Expense expenses[MAX_EXPENSES];
    int count = 0;
    int choice;

    loadExpenses(expenses, &count);

    while (1) {
        printf("\n--- Expense Tracker ---\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Delete Expense\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense(expenses, &count);
                break;
            case 2:
                viewExpenses(expenses, count);
                break;
            case 3:
                deleteExpense(expenses, &count);
                break;
            case 4:
                saveExpenses(expenses, count);
                printf("Exiting... Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}

void addExpense(Expense expenses[], int *count) {
    if (*count >= MAX_EXPENSES) {
        printf("Cannot add more expenses, limit reached!\n");
        return;
    }
    
    Expense newExpense;
    printf("Enter description: ");
    getchar(); // clear the buffer
    fgets(newExpense.description, sizeof(newExpense.description), stdin);
    newExpense.description[strcspn(newExpense.description, "\n")] = 0; // remove newline

    printf("Enter amount: ");
    scanf("%f", &newExpense.amount);

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", newExpense.date);

    expenses[*count] = newExpense;
    (*count)++;
    printf("Expense added successfully!\n");
}

void viewExpenses(Expense expenses[], int count) {
    printf("\n--- Expenses ---\n");
    if (count == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%d. %s | %.2f | %s\n", i + 1, expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

void deleteExpense(Expense expenses[], int *count) {
    int index;
    viewExpenses(expenses, *count);
    if (*count == 0) return;

    printf("Enter the number of the expense to delete: ");
    scanf("%d", &index);

    if (index < 1 || index > *count) {
        printf("Invalid index! No expense deleted.\n");
        return;
    }

    for (int i = index - 1; i < *count - 1; i++) {
        expenses[i] = expenses[i + 1];
    }

    (*count)--;
    printf("Expense deleted successfully!\n");
}

void saveExpenses(Expense expenses[], int count) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Error saving expenses.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%f,%s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }

    fclose(file);
    printf("Expenses saved successfully!\n");
}

void loadExpenses(Expense expenses[], int *count) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        return; // No saved expenses, start fresh
    }

    while (fscanf(file, " %49[^,],%f,%10s", expenses[*count].description, &expenses[*count].amount, expenses[*count].date) == 3) {
        (*count)++;
    }

    fclose(file);
}