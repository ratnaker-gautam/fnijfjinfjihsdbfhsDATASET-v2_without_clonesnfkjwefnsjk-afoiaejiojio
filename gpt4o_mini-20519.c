//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define DESCRIPTION_LENGTH 50

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} Expense;

void add_expense(Expense expenses[], int *count);
void display_expenses(const Expense expenses[], int count);
void save_expenses_to_file(const Expense expenses[], int count);
void load_expenses_from_file(Expense expenses[], int *count);
void show_menu();

int main() {
    Expense expenses[MAX_EXPENSES];
    int count = 0;
    load_expenses_from_file(expenses, &count);
    
    int choice;
    do {
        show_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_expense(expenses, &count);
                break;
            case 2:
                display_expenses(expenses, count);
                break;
            case 3:
                save_expenses_to_file(expenses, count);
                printf("Expenses saved successfully!\n");
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void show_menu() {
    printf("\nExpense Tracker Menu:\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Save Expenses\n");
    printf("4. Exit\n");
}

void add_expense(Expense expenses[], int *count) {
    if (*count >= MAX_EXPENSES) {
        printf("Expense limit reached! Cannot add more expenses.\n");
        return;
    }
    
    Expense new_expense;
    printf("Enter the description of the expense: ");
    getchar(); // Consume newline character left by scanf
    fgets(new_expense.description, DESCRIPTION_LENGTH, stdin);
    new_expense.description[strcspn(new_expense.description, "\n")] = 0; // Remove newline

    printf("Enter the amount of the expense: ");
    scanf("%f", &new_expense.amount);
    
    expenses[*count] = new_expense;
    (*count)++;
    printf("Expense added successfully!\n");
}

void display_expenses(const Expense expenses[], int count) {
    if (count == 0) {
        printf("No expenses to display.\n");
        return;
    }

    printf("\n--- List of Expenses ---\n");
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        printf("Expense %d: %s - $%.2f\n", i + 1, expenses[i].description, expenses[i].amount);
        total += expenses[i].amount;
    }
    printf("------------------------\n");
    printf("Total Expenses: $%.2f\n", total);
}

void save_expenses_to_file(const Expense expenses[], int count) {
    FILE *file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Could not open file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%.2f\n", expenses[i].description, expenses[i].amount);
    }
    fclose(file);
}

void load_expenses_from_file(Expense expenses[], int *count) {
    FILE *file = fopen("expenses.txt", "r");
    if (file == NULL) {
        printf("No previous expenses found, starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%f\n", expenses[*count].description, &expenses[*count].amount) != EOF) {
        (*count)++;
        if (*count >= MAX_EXPENSES) {
            printf("Reached the maximum number of expenses that can be loaded from the file.\n");
            break;
        }
    }
    fclose(file);
}