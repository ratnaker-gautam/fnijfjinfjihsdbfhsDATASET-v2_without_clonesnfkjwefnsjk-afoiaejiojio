//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char description[MAX_NAME_LENGTH];
    float amount;
} Transaction;

typedef struct {
    Transaction transactions[MAX_TRANSACTIONS];
    int transaction_count;
} FinancePlanner;

void initialize_planner(FinancePlanner *planner) {
    planner->transaction_count = 0;
}

void add_transaction(FinancePlanner *planner) {
    if (planner->transaction_count >= MAX_TRANSACTIONS) {
        printf("Transaction limit reached. Cannot add more transactions.\n");
        return;
    }

    Transaction new_transaction;
    printf("Enter transaction description: ");
    fgets(new_transaction.description, MAX_NAME_LENGTH, stdin);
    new_transaction.description[strcspn(new_transaction.description, "\n")] = '\0'; // Remove newline

    printf("Enter transaction amount: ");
    scanf("%f", &new_transaction.amount);
    
    getchar(); // Consume the trailing newline character

    planner->transactions[planner->transaction_count] = new_transaction;
    planner->transaction_count++;

    printf("Transaction added successfully!\n");
}

void view_transactions(FinancePlanner *planner) {
    if (planner->transaction_count == 0) {
        printf("No transactions available.\n");
        return;
    }

    printf("\nTransactions:\n");
    for (int i = 0; i < planner->transaction_count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, planner->transactions[i].description, planner->transactions[i].amount);
    }
}

void calculate_total(FinancePlanner *planner) {
    float total = 0.0f;
    for (int i = 0; i < planner->transaction_count; i++) {
        total += planner->transactions[i].amount;
    }
    printf("\nTotal expenditure/income: $%.2f\n", total);
}

void save_plan(FinancePlanner *planner) {
    FILE *file = fopen("finance_plan.txt", "w");
    if (file == NULL) {
        printf("Error creating file.\n");
        return;
    }

    for (int i = 0; i < planner->transaction_count; i++) {
        fprintf(file, "%s - %.2f\n", planner->transactions[i].description, planner->transactions[i].amount);
    }

    fclose(file);
    printf("Finance plan saved to finance_plan.txt\n");
}

void load_plan(FinancePlanner *planner) {
    FILE *file = fopen("finance_plan.txt", "r");
    if (file == NULL) {
        printf("No saved finance plan found.\n");
        return;
    }

    initialize_planner(planner);
    while (fscanf(file, "%49[^-] - %f\n", planner->transactions[planner->transaction_count].description, &planner->transactions[planner->transaction_count].amount) == 2) {
        planner->transaction_count++;
    }

    fclose(file);
    printf("Finance plan loaded successfully!\n");
}

int main() {
    FinancePlanner planner;
    initialize_planner(&planner);

    int choice;
    do {
        printf("\n--- Personal Finance Planner ---\n");
        printf("1. Add Transaction\n");
        printf("2. View Transactions\n");
        printf("3. Calculate Total\n");
        printf("4. Save Plan\n");
        printf("5. Load Plan\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume the trailing newline character

        switch (choice) {
            case 1:
                add_transaction(&planner);
                break;
            case 2:
                view_transactions(&planner);
                break;
            case 3:
                calculate_total(&planner);
                break;
            case 4:
                save_plan(&planner);
                break;
            case 5:
                load_plan(&planner);
                break;
            case 0:
                printf("Exiting the Personal Finance Planner. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please choose again.\n");
        }
    } while (choice != 0);

    return 0;
}