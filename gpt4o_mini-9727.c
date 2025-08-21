//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define DESCRIPTION_LENGTH 50

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
    char date[11]; // format: YYYY-MM-DD
} Expense;

void addExpense(Expense *, int *);
void displayExpenses(Expense *, int);
void sortExpenses(Expense *, int);
void saveExpenses(Expense *, int);
void loadExpenses(Expense *, int *);

int main() {
    Expense expenses[MAX_EXPENSES];
    int expenseCount = 0;
    int choice;

    loadExpenses(expenses, &expenseCount);

    while (1) {
        printf("\n=== Expense Tracker ===\n");
        printf("1. Add Expense\n");
        printf("2. Display Expenses\n");
        printf("3. Sort Expenses\n");
        printf("4. Save Expenses\n");
        printf("5. Load Expenses\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense(expenses, &expenseCount);
                break;
            case 2:
                displayExpenses(expenses, expenseCount);
                break;
            case 3:
                sortExpenses(expenses, expenseCount);
                printf("Expenses sorted successfully!\n");
                break;
            case 4:
                saveExpenses(expenses, expenseCount);
                break;
            case 5:
                loadExpenses(expenses, &expenseCount);
                break;
            case 6:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void addExpense(Expense *expenses, int *count) {
    if (*count >= MAX_EXPENSES) {
        printf("Expense limit reached! Cannot add more.\n");
        return;
    }
    printf("Enter expense description: ");
    getchar(); // to consume newline character
    fgets(expenses[*count].description, DESCRIPTION_LENGTH, stdin);
    expenses[*count].description[strcspn(expenses[*count].description, "\n")] = 0; // remove newline

    printf("Enter amount: ");
    scanf("%f", &expenses[*count].amount);

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", expenses[*count].date);

    (*count)++;
    printf("Expense added successfully!\n");
}

void displayExpenses(Expense *expenses, int count) {
    printf("\n--- Displaying All Expenses ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Description: %s, Amount: %.2f, Date: %s\n", 
               i + 1, expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

void sortExpenses(Expense *expenses, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (expenses[j].amount > expenses[j + 1].amount) {
                Expense temp = expenses[j];
                expenses[j] = expenses[j + 1];
                expenses[j + 1] = temp;
            }
        }
    }
}

void saveExpenses(Expense *expenses, int count) {
    FILE *file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%.2f,%s\n", expenses[i].description, 
                expenses[i].amount, expenses[i].date);
    }
    fclose(file);
    printf("Expenses saved successfully!\n");
}

void loadExpenses(Expense *expenses, int *count) {
    FILE *file = fopen("expenses.txt", "r");
    if (file == NULL) {
        printf("No previous expenses found, starting fresh.\n");
        return;
    }
    while (*count < MAX_EXPENSES && fscanf(file, "%49[^,],%f,%10s\n", 
           expenses[*count].description, &expenses[*count].amount, expenses[*count].date) == 3) {
        (*count)++;
    }
    fclose(file);
    printf("Expenses loaded successfully! Total expenses: %d\n", *count);
}