//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_DESC_LEN 50

typedef struct {
    char description[MAX_DESC_LEN];
    float amount;
    char date[11]; // Format: YYYY-MM-DD
} Expense;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int count;
} ExpenseTracker;

// Function prototypes
void addExpense(ExpenseTracker *tracker);
void viewExpenses(const ExpenseTracker *tracker);
void saveExpenses(const ExpenseTracker *tracker, const char *filename);
void loadExpenses(ExpenseTracker *tracker, const char *filename);
void showMenu();

int main() {
    ExpenseTracker tracker = { .count = 0 };
    int choice;
    char filename[] = "expenses.txt";
    loadExpenses(&tracker, filename);

    while (1) {
        showMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                viewExpenses(&tracker);
                break;
            case 3:
                saveExpenses(&tracker, filename);
                break;
            case 4:
                loadExpenses(&tracker, filename);
                break;
            case 5:
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

void showMenu() {
    printf("\nExpense Tracker Menu:\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Save Expenses to File\n");
    printf("4. Load Expenses from File\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

void addExpense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_EXPENSES) {
        printf("Expense limit reached. Cannot add more expenses.\n");
        return;
    }

    Expense newExpense;
    printf("Enter description: ");
    getchar();  // Consume newline character
    fgets(newExpense.description, MAX_DESC_LEN, stdin);
    newExpense.description[strcspn(newExpense.description, "\n")] = 0; // Remove newline

    printf("Enter amount: ");
    scanf("%f", &newExpense.amount);
    
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", newExpense.date);
    
    tracker->expenses[tracker->count] = newExpense;
    tracker->count++;
    printf("Expense added successfully!\n");
}

void viewExpenses(const ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("\nRecorded Expenses:\n");
    printf("--------------------------------------------------\n");
    printf("%-20s %-10s %s\n", "Description", "Amount", "Date");
    printf("--------------------------------------------------\n");

    for (int i = 0; i < tracker->count; i++) {
        printf("%-20s $%-9.2f %s\n", tracker->expenses[i].description, tracker->expenses[i].amount, tracker->expenses[i].date);
    }
    printf("--------------------------------------------------\n");
}

void saveExpenses(const ExpenseTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s|%.2f|%s\n", tracker->expenses[i].description, tracker->expenses[i].amount, tracker->expenses[i].date);
    }

    fclose(file);
    printf("Expenses saved successfully to %s\n", filename);
}

void loadExpenses(ExpenseTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file for reading. It may not exist.\n");
        return;
    }

    tracker->count = 0;
    while (fscanf(file, "%49[^|]|%f|%10s\n", 
                  tracker->expenses[tracker->count].description,
                  &tracker->expenses[tracker->count].amount,
                  tracker->expenses[tracker->count].date) == 3) {
        tracker->count++;
    }

    fclose(file);
    printf("Loaded %d expenses from %s\n", tracker->count, filename);
}