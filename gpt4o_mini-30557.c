//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define DESC_LENGTH 100
#define CATEGORY_LENGTH 50

typedef struct {
    char description[DESC_LENGTH];
    float amount;
    char category[CATEGORY_LENGTH];
} Expense;

typedef struct {
    Expense entries[MAX_ENTRIES];
    int count;
} ExpenseTracker;

void initializeTracker(ExpenseTracker* tracker) {
    tracker->count = 0;
}

void addExpense(ExpenseTracker* tracker, const char* description, float amount, const char* category) {
    if (tracker->count < MAX_ENTRIES) {
        strncpy(tracker->entries[tracker->count].description, description, DESC_LENGTH);
        tracker->entries[tracker->count].amount = amount;
        strncpy(tracker->entries[tracker->count].category, category, CATEGORY_LENGTH);
        tracker->count++;
    } else {
        printf("Expense Tracker is full. Cannot add more entries.\n");
    }
}

void viewExpenses(const ExpenseTracker* tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    printf("\n----- Expense List -----\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("Entry %d: Description: '%s', Amount: %.2f, Category: '%s'\n",
               i + 1, tracker->entries[i].description, tracker->entries[i].amount, tracker->entries[i].category);
    }
    printf("------------------------\n");
}

float calculateTotal(const ExpenseTracker* tracker) {
    float total = 0.0f;
    for (int i = 0; i < tracker->count; i++) {
        total += tracker->entries[i].amount;
    }
    return total;
}

void saveExpensesToFile(const ExpenseTracker* tracker, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s,%.2f,%s\n",
                tracker->entries[i].description,
                tracker->entries[i].amount,
                tracker->entries[i].category);
    }
    fclose(file);
    printf("Expenses saved to '%s'.\n", filename);
}

void loadExpensesFromFile(ExpenseTracker* tracker, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading. File may not exist.\n");
        return;
    }
    char line[256];
    while (fgets(line, sizeof(line), file) && tracker->count < MAX_ENTRIES) {
        char description[DESC_LENGTH];
        float amount;
        char category[CATEGORY_LENGTH];
        
        sscanf(line, "%99[^,],%f,%49[^\n]", description, &amount, category);
        addExpense(tracker, description, amount, category);
    }
    fclose(file);
    printf("Expenses loaded from '%s'.\n", filename);
}

void clearExpenses(ExpenseTracker* tracker) {
    tracker->count = 0;
    printf("All expenses cleared.\n");
}

int main() {
    ExpenseTracker tracker;
    initializeTracker(&tracker);
    int choice;
    char description[DESC_LENGTH];
    float amount;
    char category[CATEGORY_LENGTH];
    char filename[100] = "expenses.txt";

    do {
        printf("----- Expense Tracker Menu -----\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Calculate Total Expenses\n");
        printf("4. Save Expenses to File\n");
        printf("5. Load Expenses from File\n");
        printf("6. Clear All Expenses\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Consume the newline

        switch (choice) {
            case 1:
                printf("Enter expense description: ");
                fgets(description, DESC_LENGTH, stdin);
                description[strcspn(description, "\n")] = 0; // Remove newline
                printf("Enter expense amount: ");
                scanf("%f", &amount);
                getchar();  // Consume the newline
                printf("Enter expense category: ");
                fgets(category, CATEGORY_LENGTH, stdin);
                category[strcspn(category, "\n")] = 0; // Remove newline
                addExpense(&tracker, description, amount, category);
                break;
            case 2:
                viewExpenses(&tracker);
                break;
            case 3:
                printf("Total Expenses: %.2f\n", calculateTotal(&tracker));
                break;
            case 4:
                saveExpensesToFile(&tracker, filename);
                break;
            case 5:
                loadExpensesFromFile(&tracker, filename);
                break;
            case 6:
                clearExpenses(&tracker);
                break;
            case 7:
                printf("Exiting the program. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
                break;
        }
    } while (choice != 7);

    return 0;
}