//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} Transaction;

typedef struct {
    Transaction transactions[MAX_ENTRIES];
    int count;
} FinanceTracker;

void initializeTracker(FinanceTracker* tracker) {
    tracker->count = 0;
}

void addTransaction(FinanceTracker* tracker) {
    if (tracker->count >= MAX_ENTRIES) {
        printf("Transaction limit reached.\n");
        return;
    }
    Transaction newTransaction;

    printf("Enter transaction name: ");
    scanf("%s", newTransaction.name);
    printf("Enter transaction amount: ");
    scanf("%f", &newTransaction.amount);

    tracker->transactions[tracker->count] = newTransaction;
    tracker->count++;
    printf("Transaction added successfully!\n");
}

void displayTransactions(const FinanceTracker* tracker) {
    if (tracker->count == 0) {
        printf("No transactions recorded.\n");
        return;
    }
    printf("\n--- Transaction List ---\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%d. %s: $%.2f\n", i + 1, tracker->transactions[i].name, tracker->transactions[i].amount);
    }
}

void calculateTotal(const FinanceTracker* tracker) {
    float total = 0.0;
    for (int i = 0; i < tracker->count; i++) {
        total += tracker->transactions[i].amount;
    }
    printf("\nTotal expenses/income: $%.2f\n", total);
}

void saveToFile(const FinanceTracker* tracker) {
    FILE* file = fopen("transactions.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s: $%.2f\n", tracker->transactions[i].name, tracker->transactions[i].amount);
    }
    fclose(file);
    printf("Transactions saved to transactions.txt\n");
}

void loadFromFile(FinanceTracker* tracker) {
    FILE* file = fopen("transactions.txt", "r");
    if (file == NULL) {
        printf("No previous transactions found.\n");
        return;
    }
    while (fscanf(file, "%49[^:]: %f\n", tracker->transactions[tracker->count].name, &tracker->transactions[tracker->count].amount) == 2) {
        tracker->count++;
        if (tracker->count >= MAX_ENTRIES) {
            break;
        }
    }
    fclose(file);
    printf("Transactions loaded. Total %d entries.\n", tracker->count);
}

void displayMenu() {
    printf("\n=== Personal Finance Planner ===\n");
    printf("1. Add Transaction\n");
    printf("2. Display Transactions\n");
    printf("3. Calculate Total\n");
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
                displayTransactions(&tracker);
                break;
            case 3:
                calculateTotal(&tracker);
                break;
            case 4:
                saveToFile(&tracker);
                break;
            case 5:
                loadFromFile(&tracker);
                break;
            case 6:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}