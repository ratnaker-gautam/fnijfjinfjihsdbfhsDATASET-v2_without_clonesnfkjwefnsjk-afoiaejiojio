//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define DESCRIPTION_LENGTH 50
#define FILENAME "expenses.txt"

// Struct to store expense details
typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} Expense;

// Function prototypes
void addExpense();
void viewExpenses();
void removeExpense();
void loadExpenses(Expense expenses[], int *count);
void saveExpenses(Expense expenses[], int count);

int main() {
    int choice;
    do {
        printf("\n===== Expense Tracker =====\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Remove Expense\n");
        printf("4. Exit\n");
        printf("==========================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense();
                break;
            case 2:
                viewExpenses();
                break;
            case 3:
                removeExpense();
                break;
            case 4:
                printf("Exiting the Expense Tracker. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

// Function to add an expense
void addExpense() {
    Expense expense;
    FILE *file = fopen(FILENAME, "a");
    if (file == NULL) {
        fprintf(stderr, "Error opening file!\n");
        return;
    }

    printf("Enter expense description: ");
    getchar(); // Consume trailing newline from previous input
    fgets(expense.description, DESCRIPTION_LENGTH, stdin);
    expense.description[strcspn(expense.description, "\n")] = 0; // Remove newline

    printf("Enter expense amount: ");
    scanf("%f", &expense.amount);

    fprintf(file, "%s %.2f\n", expense.description, expense.amount);
    fclose(file);
    printf("Expense added successfully!\n");
}

// Function to view all expenses
void viewExpenses() {
    FILE *file = fopen(FILENAME, "r");
    Expense expense;
    
    if (file == NULL) {
        fprintf(stderr, "Error opening file or no expenses recorded.\n");
        return;
    }

    printf("\n===== Recorded Expenses =====\n");
    while (fscanf(file, "%49s %f", expense.description, &expense.amount) == 2) {
        printf("Description: %s, Amount: %.2f\n", expense.description, expense.amount);
    }
    fclose(file);
}

// Function to remove an expense
void removeExpense() {
    Expense expenses[MAX_EXPENSES];
    int count = 0, index;
    loadExpenses(expenses, &count);

    if (count == 0) {
        printf("No expenses to remove!\n");
        return;
    }

    printf("\n===== Recorded Expenses =====\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Description: %s, Amount: %.2f\n", i + 1, expenses[i].description, expenses[i].amount);
    }

    printf("Enter the index of the expense to remove (1-%d): ", count);
    scanf("%d", &index);
    
    if (index < 1 || index > count) {
        printf("Invalid index!\n");
        return;
    }

    // Shift expenses to remove the selected one
    for (int i = index - 1; i < count - 1; i++) {
        expenses[i] = expenses[i + 1];
    }
    count--;

    saveExpenses(expenses, count);
    printf("Expense removed successfully!\n");
}

// Function to load expenses from file into an array
void loadExpenses(Expense expenses[], int *count) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        *count = 0;
        return;
    }

    while (fscanf(file, "%49s %f", expenses[*count].description, &expenses[*count].amount) == 2) {
        (*count)++;
    }
    fclose(file);
}

// Function to save the current expenses back to the file
void saveExpenses(Expense expenses[], int count) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %.2f\n", expenses[i].description, expenses[i].amount);
    }
    fclose(file);
}