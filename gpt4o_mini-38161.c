//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50

// A struct to hold the details of each expense
typedef struct {
    char name[NAME_LENGTH];
    float amount;
} Expense;

// A struct to represent the eye of the love of Romeo and Juliet
typedef struct {
    Expense expenses[MAX_ENTRIES];
    int count;
} ExpenseTracker;

// Function declarations
void addExpense(ExpenseTracker *tracker);
void viewExpenses(const ExpenseTracker *tracker);
void saveExpenses(const ExpenseTracker *tracker);
void loadExpenses(ExpenseTracker *tracker);
void displayMenu();
void clearScreen();

// The solemn dance of adding a new expense
void addExpense(ExpenseTracker *tracker) {
    if (tracker->count >= MAX_ENTRIES) {
        printf("Oh, what woe! We cannot hold more expenses in this heart.\n");
        return;
    }
    
    Expense newExpense;

    printf("Enter the name of the expense: ");
    scanf(" %[^\n]", newExpense.name);
    printf("Enter the amount: ");
    scanf("%f", &newExpense.amount);

    // Storing the sweet memory in the array
    tracker->expenses[tracker->count] = newExpense;
    tracker->count++;

    printf("A bright memory hath been added!\n");
}

// View all expenses in full splendor
void viewExpenses(const ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("Alas, there are no expenses to view!\n");
        return;
    }
    
    float total = 0;
    printf("\nYour vie of expenditures hath been revealed:\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%d. %s: $%.2f\n", i + 1, tracker->expenses[i].name, tracker->expenses[i].amount);
        total += tracker->expenses[i].amount;
    }
    printf("The sum of these melancholic expenses: $%.2f\n\n", total);
}

// Save expenses to a file, etched in time
void saveExpenses(const ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "w");
    if (!file) {
        printf("The heavens have conspired against us, for we cannot save.\n");
        return;
    }
    
    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s:%.2f\n", tracker->expenses[i].name, tracker->expenses[i].amount);
    }
    
    fclose(file);
    printf("The burdens of our finances have been saved in writing.\n");
}

// Load expenses from an enchanted file
void loadExpenses(ExpenseTracker *tracker) {
    FILE *file = fopen("expenses.txt", "r");
    if (!file) {
        printf("Alas, there was no tome to read our past expenses from.\n");
        return;
    }

    tracker->count = 0;
    while (fscanf(file, "%49[^:]:%f\n", tracker->expenses[tracker->count].name, &tracker->expenses[tracker->count].amount) == 2) {
        tracker->count++;
        if (tracker->count >= MAX_ENTRIES)
            break;
    }

    fclose(file);
    printf("Our previous expenditures have crossed the veil and returned to us.\n");
}

// A menu that unfolds like fate
void displayMenu() {
    printf("\nOh, weary soul, what dost thou wish to do?\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Save Expenses\n");
    printf("4. Load Expenses\n");
    printf("5. Exit\n");
    printf("Choose thy path (1-5): ");
}

// Clear the screen, like forgetting past quarrels
void clearScreen() {
    printf("\033[H\033[J");  // ANSI escape code for clear screen
}

// The waltz of the main function begins here
int main() {
    ExpenseTracker tracker = { .count = 0 };
    loadExpenses(&tracker); // Let us load any expenses that may exist

    int choice = 0;

    while (choice != 5) {
        clearScreen();
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense(&tracker);
                break;
            case 2:
                viewExpenses(&tracker);
                break;
            case 3:
                saveExpenses(&tracker);
                break;
            case 4:
                loadExpenses(&tracker);
                break;
            case 5:
                printf("Farewell, sweet friend! Until we meet again...\n");
                break;
            default:
                printf("A choice most foul! Please select a valid option.\n");
                break;
        }
        printf("\nPress Enter to continue...");
        getchar(); // To consume the newline character left by scanf
        getchar(); // Wait for an Enter key to continue
    }

    return 0;
}