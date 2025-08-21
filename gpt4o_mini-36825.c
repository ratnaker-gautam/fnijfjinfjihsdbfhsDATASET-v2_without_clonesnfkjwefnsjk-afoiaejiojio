//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define DESCRIPTION_LENGTH 50

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
    char category[20];
    char date[11]; // Format: YYYY-MM-DD
} Expense;

typedef struct {
    Expense expenses[MAX_ENTRIES];
    int count;
} ExpenseTracker;

void initializeTracker(ExpenseTracker *tracker) {
    tracker->count = 0;
}

void addExpense(ExpenseTracker *tracker, const char *description, float amount, const char *category, const char *date) {
    if (tracker->count < MAX_ENTRIES) {
        strcpy(tracker->expenses[tracker->count].description, description);
        tracker->expenses[tracker->count].amount = amount;
        strcpy(tracker->expenses[tracker->count].category, category);
        strcpy(tracker->expenses[tracker->count].date, date);
        tracker->count++;
    } else {
        printf("Cannot add more expenses. Maximum limit reached.\n");
    }
}

void displayExpenses(const ExpenseTracker *tracker) {
    if (tracker->count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("+-------------------------+---------+------------------+------------+\n");
    printf("| Description             | Amount  | Category         | Date       |\n");
    printf("+-------------------------+---------+------------------+------------+\n");
    
    float total = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        printf("| %-23s | %-6.2f | %-16s | %-10s |\n", 
                tracker->expenses[i].description, 
                tracker->expenses[i].amount, 
                tracker->expenses[i].category, 
                tracker->expenses[i].date);
        total += tracker->expenses[i].amount;
    }
    printf("+-------------------------+---------+------------------+------------+\n");
    printf("Total Expenses: %.2f\n", total);
}

void saveToFile(const ExpenseTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s,%f,%s,%s\n", 
                tracker->expenses[i].description, 
                tracker->expenses[i].amount, 
                tracker->expenses[i].category,
                tracker->expenses[i].date);
    }
    fclose(file);
    printf("Expenses saved to %s successfully.\n", filename);
}

void loadFromFile(ExpenseTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%f,%19[^,],%10s\n", 
                  tracker->expenses[tracker->count].description,
                  &tracker->expenses[tracker->count].amount,
                  tracker->expenses[tracker->count].category,
                  tracker->expenses[tracker->count].date) != EOF) {
        tracker->count++;
        if (tracker->count == MAX_ENTRIES) {
            printf("Reached maximum entries limit while loading from file.\n");
            break;
        }
    }
    fclose(file);
    printf("Expenses loaded from %s successfully. %d entries added.\n", filename, tracker->count);
}

void menu() {
    printf("Expense Tracker\n");
    printf("1. Add Expense\n");
    printf("2. Display Expenses\n");
    printf("3. Save to File\n");
    printf("4. Load from File\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    ExpenseTracker tracker;
    initializeTracker(&tracker);
    int choice;
    char description[DESCRIPTION_LENGTH], category[20], date[11], filename[100];
    float amount;

    do {
        menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter Description: ");
                getchar(); // clear newline
                fgets(description, sizeof(description), stdin);
                description[strcspn(description, "\n")] = 0; // remove newline
                printf("Enter Amount: ");
                scanf("%f", &amount);
                printf("Enter Category: ");
                getchar(); // clear newline
                fgets(category, sizeof(category), stdin);
                category[strcspn(category, "\n")] = 0; // remove newline
                printf("Enter Date (YYYY-MM-DD): ");
                scanf("%10s", date);
                addExpense(&tracker, description, amount, category, date);
                break;
            case 2:
                displayExpenses(&tracker);
                break;
            case 3:
                printf("Enter filename to save: ");
                scanf("%99s", filename);
                saveToFile(&tracker, filename);
                break;
            case 4:
                printf("Enter filename to load: ");
                scanf("%99s", filename);
                loadFromFile(&tracker, filename);
                break;
            case 5:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}