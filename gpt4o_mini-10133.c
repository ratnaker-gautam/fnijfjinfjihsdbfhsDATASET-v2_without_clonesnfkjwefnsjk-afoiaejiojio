//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define DESCRIPTION_LENGTH 50

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} Expense;

void addExpense(Expense expenses[], int *num_expenses);
void viewExpenses(Expense expenses[], int num_expenses);
void saveExpensesToFile(Expense expenses[], int num_expenses);
void loadExpensesFromFile(Expense expenses[], int *num_expenses);

int main() {
    Expense expenses[MAX_EXPENSES];
    int num_expenses = 0;
    int choice;

    loadExpensesFromFile(expenses, &num_expenses);

    do {
        printf("\n=====================\n");
        printf("   Expense Tracker   \n");
        printf("=====================\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Save Expenses to File\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense(expenses, &num_expenses);
                break;
            case 2:
                viewExpenses(expenses, num_expenses);
                break;
            case 3:
                saveExpensesToFile(expenses, num_expenses);
                break;
            case 4:
                printf("Exiting... Have a great day!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

void addExpense(Expense expenses[], int *num_expenses) {
    if (*num_expenses < MAX_EXPENSES) {
        printf("Enter expense description: ");
        getchar();  // consume newline
        fgets(expenses[*num_expenses].description, DESCRIPTION_LENGTH, stdin);
        
        // Remove newline character
        expenses[*num_expenses].description[strcspn(expenses[*num_expenses].description, "\n")] = 0;

        printf("Enter expense amount: ");
        scanf("%f", &expenses[*num_expenses].amount);

        (*num_expenses)++;
        printf("Expense added successfully!\n");
    } else {
        printf("Expense limit reached! Cannot add more expenses.\n");
    }
}

void viewExpenses(Expense expenses[], int num_expenses) {
    if (num_expenses == 0) {
        printf("No expenses recorded yet. Time to start tracking!\n");
    } else {
        printf("\n--- Your Expenses ---\n");
        for (int i = 0; i < num_expenses; i++) {
            printf("%d. %s - $%.2f\n", i + 1, expenses[i].description, expenses[i].amount);
        }
        printf("---------------------\n");
    }
}

void saveExpensesToFile(Expense expenses[], int num_expenses) {
    FILE *file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    for (int i = 0; i < num_expenses; i++) {
        fprintf(file, "%s,%f\n", expenses[i].description, expenses[i].amount);
    }
    fclose(file);
    printf("Expenses saved to expenses.txt!\n");
}

void loadExpensesFromFile(Expense expenses[], int *num_expenses) {
    FILE *file = fopen("expenses.txt", "r");
    if (file == NULL) {
        return; // No pre-existing data, which is okay.
    }
  
    while (fscanf(file, "%49[^,],%f\n", expenses[*num_expenses].description, &expenses[*num_expenses].amount) == 2) {
        (*num_expenses)++;
    }
    fclose(file);
}