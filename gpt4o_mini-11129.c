//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define CATEGORY_LENGTH 50
#define DESCRIPTION_LENGTH 100

typedef struct {
    char category[CATEGORY_LENGTH];
    char description[DESCRIPTION_LENGTH];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int count;
} ExpenseTracker;

void initializeTracker(ExpenseTracker *tracker) {
    tracker->count = 0;
}

void addExpense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_EXPENSES) {
        printf("Expense list is full!\n");
        return;
    }
    
    Expense *newExpense = &tracker->expenses[tracker->count];
    
    printf("Enter category: ");
    scanf("%s", newExpense->category);
    
    printf("Enter description: ");
    scanf(" %[^\n]", newExpense->description); // Read string with spaces
    
    printf("Enter amount: ");
    scanf("%f", &newExpense->amount);
    
    tracker->count++;
    printf("Expense added successfully!\n");
}

void displayExpenses(const ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("\n--- Expenses ---\n");
    for (int i = 0; i < tracker->count; i++) {
        const Expense *exp = &tracker->expenses[i];
        printf("Category: %s\nDescription: %s\nAmount: %.2f\n\n", exp->category, exp->description, exp->amount);
    }
}

void calculateTotal(const ExpenseTracker *tracker) {
    float total = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        total += tracker->expenses[i].amount;
    }
    printf("Total Expenses: %.2f\n", total);
}

void saveExpensesToFile(const ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Could not open file for writing.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        const Expense *exp = &tracker->expenses[i];
        fprintf(file, "%s,%s,%.2f\n", exp->category, exp->description, exp->amount);
    }

    fclose(file);
    printf("Expenses saved to expenses.txt\n");
}

void loadExpensesFromFile(ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "r");
    if (file == NULL) {
        printf("No previous expenses found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%99[^,],%f\n", tracker->expenses[tracker->count].category,
                  tracker->expenses[tracker->count].description, &tracker->expenses[tracker->count].amount) == 3) {
        tracker->count++;
        if (tracker->count >= MAX_EXPENSES) {
            break;
        }
    }

    fclose(file);
    printf("Previous expenses loaded into the tracker!\n");
}

void displayMenu() {
    printf("\n--- Expense Tracker Menu ---\n");
    printf("1. Add Expense\n");
    printf("2. Display Expenses\n");
    printf("3. Calculate Total Expense\n");
    printf("4. Save Expenses to File\n");
    printf("5. Load Expenses from File\n");
    printf("6. Exit\n");
    printf("Select an option: ");
}

int main() {
    ExpenseTracker tracker;
    initializeTracker(&tracker);
    loadExpensesFromFile(&tracker);

    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                displayExpenses(&tracker);
                break;
            case 3:
                calculateTotal(&tracker);
                break;
            case 4:
                saveExpensesToFile(&tracker);
                break;
            case 5:
                loadExpensesFromFile(&tracker);
                break;
            case 6:
                printf("Exiting Expense Tracker. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}