//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define DESCRIPTION_LENGTH 100

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
    char date[11]; // Format: YYYY-MM-DD
} Expense;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int count;
} ExpenseTracker;

// Function prototypes
void initializeTracker(ExpenseTracker *tracker);
void addExpense(ExpenseTracker *tracker);
void viewExpenses(const ExpenseTracker *tracker);
void totalExpenses(const ExpenseTracker *tracker);
void saveToFile(const ExpenseTracker *tracker);
void loadFromFile(ExpenseTracker *tracker);
void displayMenu();

int main() {
    ExpenseTracker tracker;
    initializeTracker(&tracker);
    loadFromFile(&tracker);
    
    int choice;
    while (1) {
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
                totalExpenses(&tracker);
                break;
            case 4:
                saveToFile(&tracker);
                printf("Expenses saved to file.\n");
                break;
            case 5:
                loadFromFile(&tracker);
                printf("Expenses loaded from file.\n");
                break;
            case 6:
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

// Initialize the expense tracker
void initializeTracker(ExpenseTracker *tracker) {
    tracker->count = 0;
}

// Add a new expense
void addExpense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_EXPENSES) {
        printf("Expense limit reached. Cannot add more expenses.\n");
        return;
    }
    printf("Enter description: ");
    getchar(); // clear newline from previous input
    fgets(tracker->expenses[tracker->count].description, DESCRIPTION_LENGTH, stdin);
    tracker->expenses[tracker->count].description[strcspn(tracker->expenses[tracker->count].description, "\n")] = '\0'; // Remove newline

    printf("Enter amount: ");
    scanf("%f", &tracker->expenses[tracker->count].amount);

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", tracker->expenses[tracker->count].date);
    
    tracker->count++;
    printf("Expense added successfully!\n");
}

// View all expenses
void viewExpenses(const ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    
    printf("\nList of Expenses:\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%d. %s | Amount: %.2f | Date: %s\n", 
               i + 1, 
               tracker->expenses[i].description, 
               tracker->expenses[i].amount, 
               tracker->expenses[i].date);
    }
}

// Calculate and display total expenses
void totalExpenses(const ExpenseTracker *tracker) {
    float total = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        total += tracker->expenses[i].amount;
    }
    printf("Total expenses: %.2f\n", total);
}

// Save expenses to a file
void saveToFile(const ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.dat", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s,%.2f,%s\n", tracker->expenses[i].description, tracker->expenses[i].amount, tracker->expenses[i].date);
    }
    fclose(file);
}

// Load expenses from a file
void loadFromFile(ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.dat", "r");
    if (file == NULL) {
        printf("No existing expense file found.\n");
        return;
    }
    
    while (fscanf(file, "%99[^,],%f,%10s\n", 
                  tracker->expenses[tracker->count].description, 
                  &tracker->expenses[tracker->count].amount, 
                  tracker->expenses[tracker->count].date) != EOF) {
        tracker->count++;
        if (tracker->count >= MAX_EXPENSES) break; // Stop if maximum expenses reached
    }
    fclose(file);
}

// Display the menu
void displayMenu() {
    printf("\n=== Expense Tracker Menu ===\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Total Expenses\n");
    printf("4. Save Expenses\n");
    printf("5. Load Expenses\n");
    printf("6. Exit\n");
}