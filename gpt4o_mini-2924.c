//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100
#define MAX_DESCRIPTION_LENGTH 50

typedef struct {
    char description[MAX_DESCRIPTION_LENGTH];
    float amount;
    char category[MAX_DESCRIPTION_LENGTH];
} Transaction;

typedef struct {
    Transaction transactions[MAX_TRANSACTIONS];
    int count;
} ExpenseTracker;

void initialize(ExpenseTracker* tracker) {
    tracker->count = 0;
}

void addTransaction(ExpenseTracker* tracker) {
    if (tracker->count >= MAX_TRANSACTIONS) {
        printf("Transaction limit reached!\n");
        return;
    }
    
    Transaction newTransaction;
    printf("Enter description: ");
    scanf(" %[^\n]%*c", newTransaction.description); // Read a string with spaces
    printf("Enter amount (negative for expenses, positive for income): ");
    scanf("%f", &newTransaction.amount);
    printf("Enter category: ");
    scanf(" %[^\n]%*c", newTransaction.category);

    tracker->transactions[tracker->count] = newTransaction;
    tracker->count++;
    printf("Transaction added successfully!\n");
}

void viewTransactions(const ExpenseTracker* tracker) {
    if (tracker->count == 0) {
        printf("No transactions recorded.\n");
        return;
    }

    printf("Your transactions:\n");
    printf("%-20s %-10s %-15s\n", "Description", "Amount", "Category");
    for (int i = 0; i < tracker->count; i++) {
        Transaction t = tracker->transactions[i];
        printf("%-20s %-10.2f %-15s\n", t.description, t.amount, t.category);
    }
}

void calculateTotal(const ExpenseTracker* tracker) {
    float totalIncome = 0;
    float totalExpense = 0;

    for (int i = 0; i < tracker->count; i++) {
        if (tracker->transactions[i].amount < 0) {
            totalExpense += -tracker->transactions[i].amount;
        } else {
            totalIncome += tracker->transactions[i].amount;
        }
    }

    printf("Total Income: %.2f\n", totalIncome);
    printf("Total Expense: %.2f\n", totalExpense);
    printf("Net Balance: %.2f\n", totalIncome - totalExpense);
}

void saveToFile(const ExpenseTracker* tracker) {
    FILE* file = fopen("transactions.txt", "w");
    if (file == NULL) {
        printf("Error writing to file!\n");
        return;
    }
    
    for (int i = 0; i < tracker->count; i++) {
        Transaction t = tracker->transactions[i];
        fprintf(file, "%s,%.2f,%s\n", t.description, t.amount, t.category);
    }

    fclose(file);
    printf("Transactions saved to transactions.txt successfully!\n");
}

void loadFromFile(ExpenseTracker* tracker) {
    FILE* file = fopen("transactions.txt", "r");
    if (file == NULL) {
        printf("No previous transactions found.\n");
        return;
    }
    
    while(fscanf(file, " %49[^,],%f,%49[^\n]\n", 
                 tracker->transactions[tracker->count].description,
                 &tracker->transactions[tracker->count].amount,
                 tracker->transactions[tracker->count].category) != EOF) {
        tracker->count++;
        if (tracker->count >= MAX_TRANSACTIONS) {
            printf("Reached maximum transaction limit while loading!\n");
            break;
        }
    }

    fclose(file);
    printf("Transactions loaded successfully!\n");
}

int main() {
    ExpenseTracker tracker;
    initialize(&tracker);
    loadFromFile(&tracker);

    int choice;
    do {
        printf("\nExpense Tracker Menu:\n");
        printf("1. Add Transaction\n");
        printf("2. View Transactions\n");
        printf("3. Calculate Totals\n");
        printf("4. Save to File\n");
        printf("5. Load from File\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addTransaction(&tracker);
                break;
            case 2:
                viewTransactions(&tracker);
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
            case 0:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}