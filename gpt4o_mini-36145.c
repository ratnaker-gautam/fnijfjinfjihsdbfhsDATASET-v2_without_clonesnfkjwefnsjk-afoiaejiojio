//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define MAX_TRANSACTIONS 100
#define MAX_STRING_LENGTH 100

typedef struct {
    char description[MAX_STRING_LENGTH];
    float amount;
    char category[MAX_STRING_LENGTH];
} Transaction;

typedef struct {
    Transaction transactions[MAX_TRANSACTIONS];
    int transaction_count;
    float total_income;
    float total_expenses;
} PersonalFinance;

void initialize_finance(PersonalFinance *pf) {
    pf->transaction_count = 0;
    pf->total_income = 0;
    pf->total_expenses = 0;
}

void add_transaction(PersonalFinance *pf) {
    if (pf->transaction_count >= MAX_TRANSACTIONS) {
        printf("Transaction limit reached.\n");
        return;
    }
    
    Transaction new_transaction;
    printf("Enter description: ");
    scanf("%s", new_transaction.description);
    printf("Enter amount: ");
    scanf("%f", &new_transaction.amount);
    printf("Enter category: ");
    scanf("%s", new_transaction.category);

    pf->transactions[pf->transaction_count] = new_transaction;
    pf->transaction_count++;

    if (new_transaction.amount > 0) {
        pf->total_income += new_transaction.amount;
    } else {
        pf->total_expenses += -new_transaction.amount;
    }

    printf("Transaction added!\n");
}

void view_transactions(PersonalFinance *pf) {
    printf("\nTransactions:\n");
    for (int i = 0; i < pf->transaction_count; i++) {
        Transaction t = pf->transactions[i];
        printf("%d: %s | Amount: %.2f | Category: %s\n", 
               i + 1, t.description, t.amount, t.category);
    }
    printf("Total Income: %.2f\n", pf->total_income);
    printf("Total Expenses: %.2f\n", pf->total_expenses);
    printf("Net Savings: %.2f\n\n", pf->total_income - pf->total_expenses);
}

void save_to_file(PersonalFinance *pf, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Could not open file for writing.\n");
        return;
    }

    for (int i = 0; i < pf->transaction_count; i++) {
        Transaction t = pf->transactions[i];
        fprintf(file, "%s,%f,%s\n", t.description, t.amount, t.category);
    }
    fclose(file);
    printf("Transactions saved to %s\n", filename);
}

void load_from_file(PersonalFinance *pf, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file for reading.\n");
        return;
    }

    while (fscanf(file, "%99[^,],%f,%99[^\n]\n", pf->transactions[pf->transaction_count].description,
                  &pf->transactions[pf->transaction_count].amount,
                  pf->transactions[pf->transaction_count].category) == 3) {
        Transaction t = pf->transactions[pf->transaction_count];
        pf->transaction_count++;
        if (t.amount > 0) {
            pf->total_income += t.amount;
        } else {
            pf->total_expenses += -t.amount;
        }
    }
    fclose(file);
    printf("Transactions loaded from %s\n", filename);
}

void display_menu() {
    printf("Personal Finance Planner\n");
    printf("1. Add Transaction\n");
    printf("2. View Transactions\n");
    printf("3. Save Transactions\n");
    printf("4. Load Transactions\n");
    printf("5. Exit\n");
    printf("Select an option: ");
}

int main() {
    PersonalFinance pf;
    initialize_finance(&pf);
    char filename[MAX_STRING_LENGTH] = "transactions.csv";

    int choice;
    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_transaction(&pf);
                break;
            case 2:
                view_transactions(&pf);
                break;
            case 3:
                save_to_file(&pf, filename);
                break;
            case 4:
                load_from_file(&pf, filename);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option, try again.\n");
        }
    }

    return 0;
}