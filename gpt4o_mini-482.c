//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define DESCRIPTION_LENGTH 50

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} Expense;

void addExpense(Expense expenses[], int *count);
void viewExpenses(const Expense expenses[], int count);
float calculateTotal(const Expense expenses[], int count);
void saveExpenses(const Expense expenses[], int count, const char *filename);
void loadExpenses(Expense expenses[], int *count, const char *filename);

int main() {
    Expense expenses[MAX_ENTRIES];
    int count = 0;
    int choice;
    const char *filename = "expenses.txt";

    loadExpenses(expenses, &count, filename);

    do {
        printf("\n--- Expense Tracker ---\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Calculate Total Expenses\n");
        printf("4. Save Expenses\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n'); // clear the buffer
            continue;
        }

        switch (choice) {
            case 1:
                addExpense(expenses, &count);
                break;
            case 2:
                viewExpenses(expenses, count);
                break;
            case 3: {
                float total = calculateTotal(expenses, count);
                printf("Total Expenses: $%.2f\n", total);
                break;
            }
            case 4:
                saveExpenses(expenses, count, filename);
                break;
            case 5:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);
    
    return 0;
}

void addExpense(Expense expenses[], int *count) {
    if (*count >= MAX_ENTRIES) {
        printf("Cannot add more expenses, maximum limit reached!\n");
        return;
    }

    printf("Enter description of expense: ");
    scanf(" %[^\n]", expenses[*count].description);
    printf("Enter amount of expense: ");
    if (scanf("%f", &expenses[*count].amount) != 1) {
        printf("Invalid amount! Please enter a number.\n");
        while (getchar() != '\n'); // clear the buffer
        return;
    }
    (*count)++;
    printf("Expense added successfully!\n");
}

void viewExpenses(const Expense expenses[], int count) {
    if (count == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    printf("\n--- List of Expenses ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s: $%.2f\n", i + 1, expenses[i].description, expenses[i].amount);
    }
}

float calculateTotal(const Expense expenses[], int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += expenses[i].amount;
    }
    return total;
}

void saveExpenses(const Expense expenses[], int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Failed to save expenses to file.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s:%.2f\n", expenses[i].description, expenses[i].amount);
    }
    fclose(file);
    printf("Expenses saved successfully to %s.\n", filename);
}

void loadExpenses(Expense expenses[], int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("No previous expenses found, starting fresh!\n");
        return;
    }

    while (fscanf(file, " %49[^:]:%f", expenses[*count].description, &expenses[*count].amount) == 2) {
        (*count)++;
        if (*count >= MAX_ENTRIES) {
            break;
        }
    }
    fclose(file);
    printf("Loaded %d previous expense(s).\n", *count);
}