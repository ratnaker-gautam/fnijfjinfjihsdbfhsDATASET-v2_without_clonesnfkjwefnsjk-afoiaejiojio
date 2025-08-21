//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_DESC_LEN 50

typedef struct {
    char description[MAX_DESC_LEN];
    float amount;
} Expense;

void addExpense(Expense expenses[], int *count);
void viewExpenses(Expense expenses[], int count);
void totalExpenses(Expense expenses[], int count);
void saveExpensesToFile(Expense expenses[], int count);
void loadExpensesFromFile(Expense expenses[], int *count);

int main() {
    Expense expenses[MAX_EXPENSES];
    int count = 0;
    int choice;

    loadExpensesFromFile(expenses, &count);

    do {
        printf("\nExpense Tracker Menu:\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Total Expenses\n");
        printf("4. Save Expenses to File\n");
        printf("5. Load Expenses from File\n");
        printf("0. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense(expenses, &count);
                break;
            case 2:
                viewExpenses(expenses, count);
                break;
            case 3:
                totalExpenses(expenses, count);
                break;
            case 4:
                saveExpensesToFile(expenses, count);
                break;
            case 5:
                loadExpensesFromFile(expenses, &count);
                break;
            case 0:
                printf("Exiting the Expense Tracker. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

void addExpense(Expense expenses[], int *count) {
    if (*count >= MAX_EXPENSES) {
        printf("Expense list is full! Cannot add more expenses.\n");
        return;
    }

    printf("Enter expense description: ");
    scanf(" %[^\n]", expenses[*count].description);
    printf("Enter expense amount: ");
    scanf("%f", &expenses[*count].amount);

    (*count)++;
    printf("Expense added successfully!\n");
}

void viewExpenses(Expense expenses[], int count) {
    if (count == 0) {
        printf("No expenses to show.\n");
        return;
    }

    printf("\nExpenses:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, expenses[i].description, expenses[i].amount);
    }
}

void totalExpenses(Expense expenses[], int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += expenses[i].amount;
    }
    printf("Total Expenses: $%.2f\n", total);
}

void saveExpensesToFile(Expense expenses[], int count) {
    FILE *file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%.2f\n", expenses[i].description, expenses[i].amount);
    }

    fclose(file);
    printf("Expenses saved to 'expenses.txt' successfully!\n");
}

void loadExpensesFromFile(Expense expenses[], int *count) {
    FILE *file = fopen("expenses.txt", "r");
    if (file == NULL) {
        printf("No previous expenses found.\n");
        return;
    }

    *count = 0;
    while (*count < MAX_EXPENSES && fscanf(file, " %49[^,],%f", expenses[*count].description, &expenses[*count].amount) == 2) {
        (*count)++;
    }

    fclose(file);
    printf("Expenses loaded successfully! Total loaded: %d\n", *count);
}