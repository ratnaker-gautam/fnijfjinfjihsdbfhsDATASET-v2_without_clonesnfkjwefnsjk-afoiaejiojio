//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_DESCRIPTION 100

typedef struct {
    char description[MAX_DESCRIPTION];
    float amount;
    char category[MAX_DESCRIPTION];
} Expense;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int count;
} ExpenseTracker;

void initTracker(ExpenseTracker *tracker) {
    tracker->count = 0;
}

void addExpense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_EXPENSES) {
        printf("Expense limit reached! Cannot add more expenses.\n");
        return;
    }
    
    Expense *newExpense = &tracker->expenses[tracker->count];
    
    printf("Enter expense description: ");
    getchar();  // Clear newline
    fgets(newExpense->description, MAX_DESCRIPTION, stdin);
    newExpense->description[strcspn(newExpense->description, "\n")] = '\0'; // Remove newline

    printf("Enter expense amount: ");
    scanf("%f", &newExpense->amount);
    
    printf("Enter expense category: ");
    getchar();  // Clear newline
    fgets(newExpense->category, MAX_DESCRIPTION, stdin);
    newExpense->category[strcspn(newExpense->category, "\n")] = '\0'; // Remove newline

    tracker->count++;
    printf("Expense added successfully!\n");
}

void viewExpenses(const ExpenseTracker *tracker) {
    printf("\n--- List of Expenses ---\n");
    for (int i = 0; i < tracker->count; ++i) {
        printf("Description: %s | Amount: %.2f | Category: %s\n",
               tracker->expenses[i].description,
               tracker->expenses[i].amount,
               tracker->expenses[i].category);
    }
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
    }
}

float calculateTotalExpense(const ExpenseTracker *tracker) {
    float total = 0.0;
    for (int i = 0; i < tracker->count; ++i) {
        total += tracker->expenses[i].amount;
    }
    return total;
}

void deleteExpense(ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses to delete.\n");
        return;
    }

    int index;
    printf("Enter the index of the expense to delete (0 to %d): ", tracker->count - 1);
    scanf("%d", &index);

    if (index < 0 || index >= tracker->count) {
        printf("Invalid index!\n");
        return;
    }

    for (int i = index; i < tracker->count - 1; ++i) {
        tracker->expenses[i] = tracker->expenses[i + 1];
    }
    tracker->count--;
    printf("Expense deleted successfully!\n");
}

void displayMenu() {
    printf("\n--- Expense Tracker Menu ---\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Calculate Total Expense\n");
    printf("4. Delete Expense\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    ExpenseTracker tracker;
    initTracker(&tracker);

    int choice;

    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                viewExpenses(&tracker);
                break;
            case 3: {
                float total = calculateTotalExpense(&tracker);
                printf("Total Expenses: %.2f\n", total);
                break;
            }
            case 4:
                deleteExpense(&tracker);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}