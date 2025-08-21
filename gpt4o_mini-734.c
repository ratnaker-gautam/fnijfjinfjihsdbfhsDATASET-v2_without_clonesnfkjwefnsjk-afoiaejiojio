//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100
#define BUFFER_SIZE 256

typedef struct {
    char description[BUFFER_SIZE];
    char type; // 'I' for income, 'E' for expense
    float amount;
} Transaction;

typedef struct {
    Transaction transactions[MAX_TRANSACTIONS];
    int count;
} FinanceTracker;

void addTransaction(FinanceTracker *tracker);
void viewTransactions(FinanceTracker tracker);
void calculateBalance(FinanceTracker tracker);
void saveToFile(FinanceTracker tracker);
void loadFromFile(FinanceTracker *tracker);

int main() {
    FinanceTracker tracker;
    tracker.count = 0;
    
    loadFromFile(&tracker);
    
    int choice;
    do {
        printf("\nPersonal Finance Planner\n");
        printf("1. Add Transaction\n");
        printf("2. View Transactions\n");
        printf("3. Calculate Balance\n");
        printf("4. Save to File\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addTransaction(&tracker);
                break;
            case 2:
                viewTransactions(tracker);
                break;
            case 3:
                calculateBalance(tracker);
                break;
            case 4:
                saveToFile(tracker);
                break;
            case 5:
                printf("Exiting... Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 5);
    
    return 0;
}

void addTransaction(FinanceTracker *tracker) {
    if (tracker->count >= MAX_TRANSACTIONS) {
        printf("Transaction limit reached! Cannot add more.\n");
        return;
    }

    printf("Enter transaction description: ");
    getchar(); // To consume newline from previous input
    fgets(tracker->transactions[tracker->count].description, BUFFER_SIZE, stdin);
    tracker->transactions[tracker->count].description[strcspn(tracker->transactions[tracker->count].description, "\n")] = 0; // Remove newline

    printf("Enter transaction type (I for income, E for expense): ");
    scanf(" %c", &tracker->transactions[tracker->count].type);
    
    printf("Enter transaction amount: ");
    scanf("%f", &tracker->transactions[tracker->count].amount);

    tracker->count++;
    printf("Transaction added successfully!\n");
}

void viewTransactions(FinanceTracker tracker) {
    if (tracker.count == 0) {
        printf("No transactions available.\n");
        return;
    }

    printf("\nTransactions:\n");
    for (int i = 0; i < tracker.count; i++) {
        printf("%d. %s | Type: %c | Amount: %.2f\n", i+1, tracker.transactions[i].description,
               tracker.transactions[i].type, tracker.transactions[i].amount);
    }
}

void calculateBalance(FinanceTracker tracker) {
    float income = 0, expense = 0;
    
    for (int i = 0; i < tracker.count; i++) {
        if (tracker.transactions[i].type == 'I') {
            income += tracker.transactions[i].amount;
        } else if (tracker.transactions[i].type == 'E') {
            expense += tracker.transactions[i].amount;
        }
    }
    
    printf("Total Income: %.2f\nTotal Expenses: %.2f\n", income, expense);
    printf("Net Balance: %.2f\n", income - expense);
}

void saveToFile(FinanceTracker tracker) {
    FILE *file = fopen("finance_data.txt", "w");
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }

    for (int i = 0; i < tracker.count; i++) {
        fprintf(file, "%s|%c|%.2f\n", tracker.transactions[i].description,
                tracker.transactions[i].type, tracker.transactions[i].amount);
    }

    fclose(file);
    printf("Data saved to finance_data.txt successfully!\n");
}

void loadFromFile(FinanceTracker *tracker) {
    FILE *file = fopen("finance_data.txt", "r");
    if (file == NULL) {
        printf("No previous data found. Starting fresh!\n");
        return;
    }

    while (fscanf(file, "%[^|]|%c|%f\n", tracker->transactions[tracker->count].description,
          &tracker->transactions[tracker->count].type,
          &tracker->transactions[tracker->count].amount) == 3) {
        tracker->count++;
        if (tracker->count >= MAX_TRANSACTIONS) {
            break;
        }
    }

    fclose(file);
    printf("Data loaded successfully! Loaded %d transactions.\n", tracker->count);
}