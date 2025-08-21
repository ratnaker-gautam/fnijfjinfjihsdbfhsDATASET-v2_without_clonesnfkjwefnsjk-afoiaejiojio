//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    float amount;
    char date[11]; // format: YYYY-MM-DD
} Expense;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int count;
} ExpenseTracker;

void addExpense(ExpenseTracker *tracker);
void displayExpenses(const ExpenseTracker *tracker);
void displayTotalExpenses(const ExpenseTracker *tracker);
void saveToFile(const ExpenseTracker *tracker);
void loadFromFile(ExpenseTracker *tracker);

int main() {
    ExpenseTracker tracker = { .count = 0 };
    loadFromFile(&tracker);
    
    int choice;
    do {
        printf("\n=== Expense Tracker ===\n");
        printf("1. Add Expense\n");
        printf("2. Display Expenses\n");
        printf("3. Display Total Expenses\n");
        printf("4. Save & Exit\n");
        printf("5. Exit without Saving\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                displayExpenses(&tracker);
                break;
            case 3:
                displayTotalExpenses(&tracker);
                break;
            case 4:
                saveToFile(&tracker);
            case 5:
                break;
            default:
                printf("Invalid choice. Please select again.\n");
        }
        
    } while (choice != 5);
    
    return 0;
}

void addExpense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_EXPENSES) {
        printf("Expense limit reached! Cannot add more expenses.\n");
        return;
    }

    Expense newExpense;
    printf("Enter Expense Name: ");
    scanf(" %[^\n]", newExpense.name);
    printf("Enter Expense Amount: ");
    scanf("%f", &newExpense.amount);
    printf("Enter Expense Date (YYYY-MM-DD): ");
    scanf("%s", newExpense.date);
    
    tracker->expenses[tracker->count] = newExpense;
    tracker->count++;
    printf("Expense added successfully!\n");
}

void displayExpenses(const ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    
    printf("\n=== Recorded Expenses ===\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%d. %s - $%.2f on %s\n", i + 1, tracker->expenses[i].name, tracker->expenses[i].amount, tracker->expenses[i].date);
    }
}

void displayTotalExpenses(const ExpenseTracker *tracker) {
    float total = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        total += tracker->expenses[i].amount;
    }
    printf("Total Expenses: $%.2f\n", total);
}

void saveToFile(const ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Error opening file for saving!\n");
        return;
    }
    
    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s,%f,%s\n", tracker->expenses[i].name, tracker->expenses[i].amount, tracker->expenses[i].date);
    }
    fclose(file);
    printf("Expenses saved successfully!\n");
}

void loadFromFile(ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "r");
    if (file == NULL) {
        printf("No previous record found. Starting fresh.\n");
        return;
    }
    
    while (fscanf(file, " %49[^,],%f,%10s\n", tracker->expenses[tracker->count].name, &tracker->expenses[tracker->count].amount, tracker->expenses[tracker->count].date) != EOF) {
        tracker->count++;
        if (tracker->count >= MAX_EXPENSES) {
            printf("Maximum expense limit reached while loading!\n");
            break;
        }
    }
    fclose(file);
    printf("Expenses loaded successfully!\n");
}