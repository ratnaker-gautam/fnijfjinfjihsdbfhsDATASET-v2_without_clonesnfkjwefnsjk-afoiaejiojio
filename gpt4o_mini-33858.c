//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define DESC_LENGTH 50

typedef struct {
    char description[DESC_LENGTH];
    float amount;
} Expense;

typedef struct {
    Expense expenses[MAX_ENTRIES];
    int count;
} ExpenseTracker;

void addExpense(ExpenseTracker* tracker);
void viewExpenses(const ExpenseTracker* tracker);
void viewTotalExpenses(const ExpenseTracker* tracker);
void saveToFile(const ExpenseTracker* tracker);
void loadFromFile(ExpenseTracker* tracker);
void displayMenu();
void clearScreen();

int main() {
    ExpenseTracker tracker = { .count = 0 };
    loadFromFile(&tracker);
    
    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                viewExpenses(&tracker);
                break;
            case 3:
                viewTotalExpenses(&tracker);
                break;
            case 4:
                saveToFile(&tracker);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }

    } while (choice != 5);

    return 0;
}

void displayMenu() {
    clearScreen();
    printf("=== Expense Tracker ===\n");
    printf("1. Add Expense\n");
    printf("2. View All Expenses\n");
    printf("3. View Total Expenses\n");
    printf("4. Save Expenses to File\n");
    printf("5. Exit\n");
}

void addExpense(ExpenseTracker* tracker) {
    if (tracker->count >= MAX_ENTRIES) {
        printf("Expense limit reached. Cannot add more expenses.\n");
        return;
    }

    Expense expense;
    printf("Enter description (max %d characters): ", DESC_LENGTH - 1);
    getchar();  // Consume newline left in buffer
    fgets(expense.description, DESC_LENGTH, stdin);
    expense.description[strcspn(expense.description, "\n")] = 0; // Remove newline

    printf("Enter amount: ");
    scanf("%f", &expense.amount);

    tracker->expenses[tracker->count++] = expense;
    printf("Expense added!\n");
}

void viewExpenses(const ExpenseTracker* tracker) {
    clearScreen();
    printf("=== All Expenses ===\n");
    
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        printf("%d. %s: $%.2f\n", i + 1, tracker->expenses[i].description, tracker->expenses[i].amount);
    }

    printf("\nPress enter to continue...");
    getchar();
    getchar();  // Wait for user to press enter
}

void viewTotalExpenses(const ExpenseTracker* tracker) {
    clearScreen();
    printf("=== Total Expenses ===\n");

    float total = 0.0f;
    for (int i = 0; i < tracker->count; i++) {
        total += tracker->expenses[i].amount;
    }

    printf("Total Expenses: $%.2f\n", total);
    printf("\nPress enter to continue...");
    getchar();
    getchar();  // Wait for user to press enter
}

void saveToFile(const ExpenseTracker* tracker) {
    FILE* file = fopen("expenses.txt", "w");

    if (!file) {
        printf("Could not open expenses.txt for writing.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s: %.2f\n", tracker->expenses[i].description, tracker->expenses[i].amount);
    }

    fclose(file);
    printf("Expenses saved to expenses.txt\n");
}

void loadFromFile(ExpenseTracker* tracker) {
    FILE* file = fopen("expenses.txt", "r");

    if (!file) {
        printf("No previous expenses found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49[^:]: %f\n", tracker->expenses[tracker->count].description, &tracker->expenses[tracker->count].amount) == 2) {
        tracker->count++;
        if (tracker->count >= MAX_ENTRIES) {
            break;
        }
    }

    fclose(file);
    printf("Expenses loaded from expenses.txt\n");
}

void clearScreen() {
    // ANSI escape code to clear the screen for Linux terminal
    printf("\033[H\033[J");
}