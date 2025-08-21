//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_DESCRIPTION 50

typedef struct {
    char description[MAX_DESCRIPTION];
    float amount;
    char date[11]; // Format: YYYY-MM-DD
} Expense;

void addExpense(Expense expenses[], int *count);
void viewExpenses(Expense expenses[], int count);
void saveExpenses(Expense expenses[], int count);
void loadExpenses(Expense expenses[], int *count);
void displayMenu();
void clearScreen();

int main() {
    Expense expenses[MAX_EXPENSES];
    int count = 0;
    int choice;

    loadExpenses(expenses, &count);

    do {
        clearScreen();
        displayMenu();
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
                saveExpenses(expenses, count);
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
        printf("Press Enter to continue...\n");
        while (getchar() != '\n'); // Clear the newline from buffer
        getchar(); // Wait for the user to press Enter
    } while (choice != 4);

    return 0;
}

void displayMenu() {
    printf("=== Expense Tracker ===\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Save Expenses\n");
    printf("4. Exit\n");
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the terminal
}

void addExpense(Expense expenses[], int *count) {
    if (*count >= MAX_EXPENSES) {
        printf("Expense limit reached! Cannot add more expenses.\n");
        return;
    }

    Expense newExpense;
    printf("Enter description: ");
    getchar(); // Clear newline left by previous input
    fgets(newExpense.description, sizeof(newExpense.description), stdin);
    newExpense.description[strcspn(newExpense.description, "\n")] = 0; // Remove newline

    printf("Enter amount: ");
    scanf("%f", &newExpense.amount);
    
    printf("Enter date (YYYY-MM-DD): ");
    getchar(); // Clear newline
    fgets(newExpense.date, sizeof(newExpense.date), stdin);
    newExpense.date[strcspn(newExpense.date, "\n")] = 0; 

    expenses[*count] = newExpense;
    (*count)++;
    printf("Expense added successfully!\n");
}

void viewExpenses(Expense expenses[], int count) {
    if (count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("=== Expenses ===\n");
    for (int i = 0; i < count; i++) {
        printf("Expense %d: %s | Amount: %.2f | Date: %s\n", 
               i + 1, expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

void saveExpenses(Expense expenses[], int count) {
    FILE *file = fopen("expenses.txt", "w");
    if (!file) {
        printf("Error saving expenses!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s|%.2f|%s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }

    fclose(file);
    printf("Expenses saved successfully!\n");
}

void loadExpenses(Expense expenses[], int *count) {
    FILE *file = fopen("expenses.txt", "r");
    if (!file) {
        printf("No previous expenses found.\n");
        return;
    }

    while (fscanf(file, "%49[^|]|%f|%10[^\n]\n", 
                  expenses[*count].description, 
                  &expenses[*count].amount, 
                  expenses[*count].date) != EOF) {
        (*count)++;
    }

    fclose(file);
    printf("Expenses loaded successfully!\n");
}