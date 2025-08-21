//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define DESCRIPTION_LENGTH 50
#define FILENAME "expenses.txt"

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} Expense;

void addExpense(Expense *expenses, int *count) {
    if (*count >= MAX_EXPENSES) {
        printf("Expense limit reached. Cannot add more expenses.\n");
        return;
    }
    
    printf("Enter expense description: ");
    getchar(); // Clear newline
    fgets(expenses[*count].description, DESCRIPTION_LENGTH, stdin);
    expenses[*count].description[strcspn(expenses[*count].description, "\n")] = '\0'; // Remove newline
    
    printf("Enter expense amount: ");
    scanf("%f", &expenses[*count].amount);
    
    (*count)++;
    printf("Expense added successfully!\n");
}

void viewExpenses(Expense *expenses, int count) {
    if (count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("\nYour expenses:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s: $%.2f\n", i + 1, expenses[i].description, expenses[i].amount);
    }
}

void deleteExpense(Expense *expenses, int *count) {
    if (*count == 0) {
        printf("No expenses to delete.\n");
        return;
    }
    
    int index;
    printf("Enter the number of the expense to delete: ");
    scanf("%d", &index);
    
    if (index < 1 || index > *count) {
        printf("Invalid expense number.\n");
        return;
    }
    
    for (int i = index - 1; i < *count - 1; i++) {
        expenses[i] = expenses[i + 1];
    }
    
    (*count)--;
    printf("Expense deleted successfully!\n");
}

void saveExpenses(Expense *expenses, int count) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s:%.2f\n", expenses[i].description, expenses[i].amount);
    }

    fclose(file);
    printf("Expenses saved to %s.\n", FILENAME);
}

void loadExpenses(Expense *expenses, int *count) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("No existing expense data found.\n");
        return;
    }

    while (fscanf(file, "%49[^:]:%f\n", expenses[*count].description, &expenses[*count].amount) != EOF) {
        (*count)++;
        if (*count >= MAX_EXPENSES) break;
    }

    fclose(file);
    printf("Expenses loaded successfully.\n");
}

int main() {
    Expense expenses[MAX_EXPENSES];
    int count = 0;
    char choice;

    loadExpenses(expenses, &count);

    do {
        printf("\n--- Expense Tracker ---\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Delete Expense\n");
        printf("4. Save Expenses\n");
        printf("5. Exit\n");
        printf("Choose an option (1-5): ");
        scanf(" %c", &choice);

        switch (choice) {
            case '1':
                addExpense(expenses, &count);
                break;
            case '2':
                viewExpenses(expenses, count);
                break;
            case '3':
                deleteExpense(expenses, &count);
                break;
            case '4':
                saveExpenses(expenses, count);
                break;
            case '5':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != '5');

    return 0;
}