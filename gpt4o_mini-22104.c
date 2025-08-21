//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define NAME_LEN 30
#define TRANSACTION_LEN 50

typedef struct {
    char name[NAME_LEN];
    float amount;
    char type[20];  // "Income" or "Expense"
    char date[11];  // YYYY-MM-DD
    char description[TRANSACTION_LEN];
} Transaction;

typedef struct {
    Transaction transactions[MAX_ENTRIES];
    int count;
} FinanceTracker;

void initializeTracker(FinanceTracker *tracker) {
    tracker->count = 0;
}

void addTransaction(FinanceTracker *tracker) {
    if (tracker->count >= MAX_ENTRIES) {
        printf("Transaction limit reached! Cannot add more transactions.\n");
        return;
    }

    Transaction *t = &tracker->transactions[tracker->count];

    printf("Enter transaction name: ");
    scanf("%s", t->name);
    printf("Enter amount: ");
    scanf("%f", &t->amount);
    printf("Enter type (Income/Expense): ");
    scanf("%s", t->type);
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", t->date);
    printf("Enter description: ");
    getchar();  // Consume newline
    fgets(t->description, TRANSACTION_LEN, stdin);
    t->description[strcspn(t->description, "\n")] = 0; // Remove newline

    tracker->count++;
    printf("Transaction added successfully!\n");
}

void viewTransactions(FinanceTracker *tracker) {
    printf("\nAll Transactions:\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < tracker->count; i++) {
        Transaction *t = &tracker->transactions[i];
        printf("Transaction %d: %s | Amount: %.2f | Type: %s | Date: %s | Description: %s\n",
               i + 1, t->name, t->amount, t->type, t->date, t->description);
    }
    printf("----------------------------------------------------\n");
}

float calculateBalance(FinanceTracker *tracker) {
    float balance = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        if (strcmp(tracker->transactions[i].type, "Income") == 0) {
            balance += tracker->transactions[i].amount;
        } else if (strcmp(tracker->transactions[i].type, "Expense") == 0) {
            balance -= tracker->transactions[i].amount;
        }
    }
    return balance;
}

void printBalance(FinanceTracker *tracker) {
    float balance = calculateBalance(tracker);
    printf("Current balance: %.2f\n", balance);
}

void saveToFile(FinanceTracker *tracker) {
    FILE *file = fopen("finance_data.txt", "w");
    if (!file) {
        printf("Error opening file for writing!\n");
        return;
    }
    for (int i = 0; i < tracker->count; i++) {
        Transaction *t = &tracker->transactions[i];
        fprintf(file, "%s,%.2f,%s,%s,%s\n", t->name, t->amount, t->type, t->date, t->description);
    }
    fclose(file);
    printf("Data saved to finance_data.txt\n");
}

void loadFromFile(FinanceTracker *tracker) {
    FILE *file = fopen("finance_data.txt", "r");
    if (!file) {
        printf("Error opening file for reading. Starting fresh.\n");
        return;
    }
    while (fscanf(file, "%[^,],%f,%[^,],%[^,],%[^\n]\n", 
                  tracker->transactions[tracker->count].name, 
                  &tracker->transactions[tracker->count].amount, 
                  tracker->transactions[tracker->count].type, 
                  tracker->transactions[tracker->count].date, 
                  tracker->transactions[tracker->count].description) == 5) {
        tracker->count++; 
    }
    fclose(file);
    printf("Data loaded from finance_data.txt\n");
}

void displayMenu() {
    printf("\n----- Personal Finance Planner -----\n");
    printf("1. Add Transaction\n");
    printf("2. View Transactions\n");
    printf("3. Print Balance\n");
    printf("4. Save to File\n");
    printf("5. Load from File\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

int main() {
    FinanceTracker tracker;
    initializeTracker(&tracker);
    loadFromFile(&tracker);

    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addTransaction(&tracker);
                break;
            case 2:
                viewTransactions(&tracker);
                break;
            case 3:
                printBalance(&tracker);
                break;
            case 4:
                saveToFile(&tracker);
                break;
            case 5:
                loadFromFile(&tracker);
                break;
            case 6:
                printf("Exiting the Personal Finance Planner. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    } while (choice != 6);

    return 0;
}