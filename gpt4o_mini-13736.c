//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
    char type[10]; // Income or Expense
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int count;
} FinanceTracker;

void addEntry(FinanceTracker *tracker, const char *name, float amount, const char *type) {
    if (tracker->count < MAX_ENTRIES) {
        strcpy(tracker->entries[tracker->count].name, name);
        tracker->entries[tracker->count].amount = amount;
        strcpy(tracker->entries[tracker->count].type, type);
        tracker->count++;
        printf("Entry added: %s, %.2f, %s\n", name, amount, type);
    } else {
        printf("Error: Maximum entries reached.\n");
    }
}

void displayEntries(const FinanceTracker *tracker) {
    printf("\nCurrent Financial Entries:\n");
    printf("%-30s %-10s %-10s\n", "Name", "Amount", "Type");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%-30s %-10.2f %-10s\n", tracker->entries[i].name, tracker->entries[i].amount, tracker->entries[i].type);
    }
}

float calculateTotal(const FinanceTracker *tracker, const char *type) {
    float total = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        if (strcmp(tracker->entries[i].type, type) == 0) {
            total += tracker->entries[i].amount;
        }
    }
    return total;
}

void displaySummary(const FinanceTracker *tracker) {
    float totalIncome = calculateTotal(tracker, "Income");
    float totalExpense = calculateTotal(tracker, "Expense");
    float netIncome = totalIncome - totalExpense;

    printf("\nFinancial Summary:\n");
    printf("Total Income: %.2f\n", totalIncome);
    printf("Total Expenses: %.2f\n", totalExpense);
    printf("Net Income: %.2f\n", netIncome);
}

int main() {
    FinanceTracker tracker;
    tracker.count = 0;

    int choice;
    do {
        printf("\nPersonal Finance Planner\n");
        printf("1. Add Income\n");
        printf("2. Add Expense\n");
        printf("3. Display Entries\n");
        printf("4. Display Summary\n");
        printf("5. Exit\n");
        printf("Choose an option (1-5): ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            char name[MAX_NAME_LENGTH];
            float amount;
            printf("Enter income source: ");
            scanf("%s", name);
            printf("Enter amount: ");
            scanf("%f", &amount);
            addEntry(&tracker, name, amount, "Income");
        } else if (choice == 2) {
            char name[MAX_NAME_LENGTH];
            float amount;
            printf("Enter expense name: ");
            scanf("%s", name);
            printf("Enter amount: ");
            scanf("%f", &amount);
            addEntry(&tracker, name, amount, "Expense");
        } else if (choice == 3) {
            displayEntries(&tracker);
        } else if (choice == 4) {
            displaySummary(&tracker);
        } else if (choice != 5) {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    printf("Exiting the Personal Finance Planner. Goodbye!\n");
    return 0;
}