//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100
#define DESCRIPTION_LENGTH 50

typedef struct {
    char description[DESCRIPTION_LENGTH];
    float amount;
} Transaction;

typedef struct {
    Transaction transactions[MAX_TRANSACTIONS];
    int transaction_count;
} ExpenseTracker;

// Function prototypes
void initialize_tracker(ExpenseTracker *tracker);
void add_transaction(ExpenseTracker *tracker);
void view_transactions(const ExpenseTracker *tracker);
void calculate_total(const ExpenseTracker *tracker);
void save_to_file(const ExpenseTracker *tracker);
void load_from_file(ExpenseTracker *tracker);
void display_menu();
void flush_input_buffer();

int main() {
    ExpenseTracker tracker;
    initialize_tracker(&tracker);
    load_from_file(&tracker);

    int choice;

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        flush_input_buffer();

        switch (choice) {
            case 1:
                add_transaction(&tracker);
                break;
            case 2:
                view_transactions(&tracker);
                break;
            case 3:
                calculate_total(&tracker);
                break;
            case 4:
                save_to_file(&tracker);
                break;
            case 5:
                load_from_file(&tracker);
                break;
            case 6:
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void initialize_tracker(ExpenseTracker *tracker) {
    tracker->transaction_count = 0;
}

void add_transaction(ExpenseTracker *tracker) {
    if (tracker->transaction_count >= MAX_TRANSACTIONS) {
        printf("Transaction limit reached. Cannot add more transactions.\n");
        return;
    }

    Transaction *t = &tracker->transactions[tracker->transaction_count];

    printf("Enter description: ");
    fgets(t->description, DESCRIPTION_LENGTH, stdin);
    t->description[strcspn(t->description, "\n")] = 0; // Remove newline character

    printf("Enter amount: ");
    scanf("%f", &t->amount);
    flush_input_buffer();

    tracker->transaction_count++;
    printf("Transaction added successfully.\n");
}

void view_transactions(const ExpenseTracker *tracker) {
    if (tracker->transaction_count == 0) {
        printf("No transactions found.\n");
        return;
    }

    printf("Transactions:\n");
    for (int i = 0; i < tracker->transaction_count; i++) {
        printf("%d: %s - $%.2f\n", i + 1, tracker->transactions[i].description, tracker->transactions[i].amount);
    }
}

void calculate_total(const ExpenseTracker *tracker) {
    float total = 0.0f;
    
    for (int i = 0; i < tracker->transaction_count; i++) {
        total += tracker->transactions[i].amount;
    }

    printf("Total expenses: $%.2f\n", total);
}

void save_to_file(const ExpenseTracker *tracker) {
    FILE *file = fopen("transactions.txt", "w");
    if (file == NULL) {
        printf("Failed to open file for writing.\n");
        return;
    }

    for (int i = 0; i < tracker->transaction_count; i++) {
        fprintf(file, "%s,%f\n", tracker->transactions[i].description, tracker->transactions[i].amount);
    }

    fclose(file);
    printf("Transactions saved to file successfully.\n");
}

void load_from_file(ExpenseTracker *tracker) {
    FILE *file = fopen("transactions.txt", "r");
    if (file == NULL) {
        printf("No existing transactions to load.\n");
        return;
    }

    tracker->transaction_count = 0;
    while (fscanf(file, "%49[^,],%f\n", tracker->transactions[tracker->transaction_count].description,
                  &tracker->transactions[tracker->transaction_count].amount) == 2) {
        tracker->transaction_count++;
        if (tracker->transaction_count >= MAX_TRANSACTIONS) break;
    }

    fclose(file);
    printf("Transactions loaded from file successfully.\n");
}

void display_menu() {
    printf("\n=== Expense Tracker Menu ===\n");
    printf("1. Add Transaction\n");
    printf("2. View Transactions\n");
    printf("3. Calculate Total Expenses\n");
    printf("4. Save Transactions to File\n");
    printf("5. Load Transactions from File\n");
    printf("6. Exit\n");
}

void flush_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}