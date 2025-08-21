//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// LINUS-STYLE CURSING MACRO
#define CURSE(x) printf("%s: %s\n", x, "YOU SUCK")

// DATA STRUCTURES
typedef struct {
    char *name;
    double amount;
} transaction_t;

typedef struct {
    char *name;
    double balance;
    transaction_t *transactions;
    int num_transactions;
} account_t;

// FUNCTIONS
void add_transaction(account_t *account, transaction_t *transaction) {
    account->transactions = realloc(account->transactions, (account->num_transactions + 1) * sizeof(transaction_t));
    account->transactions[account->num_transactions++] = *transaction;
}

void print_account(account_t *account) {
    printf("%s: %.2f\n", account->name, account->balance);
    for (int i = 0; i < account->num_transactions; i++) {
        printf("  %s: %.2f\n", account->transactions[i].name, account->transactions[i].amount);
    }
}

int main(int argc, char **argv) {
    // CHECK FOR USAGE
    if (argc != 2) {
        CURSE(argv[0]);
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // OPEN FILE
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        CURSE(argv[1]);
        printf("Error opening file %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // PARSE FILE
    char line[1024];
    account_t accounts[100];
    int num_accounts = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        // GET ACCOUNT NAME
        char *name = strtok(line, ":");
        if (name == NULL) {
            continue;
        }

        // GET ACCOUNT BALANCE
        char *balance_str = strtok(NULL, ":");
        if (balance_str == NULL) {
            continue;
        }
        double balance = atof(balance_str);

        // CREATE ACCOUNT
        account_t account;
        account.name = strdup(name);
        account.balance = balance;
        account.transactions = NULL;
        account.num_transactions = 0;
        accounts[num_accounts++] = account;

        // GET TRANSACTIONS
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (line[0] == '\n') {
                break;
            }

            // GET TRANSACTION NAME
            char *transaction_name = strtok(line, ":");
            if (transaction_name == NULL) {
                continue;
            }

            // GET TRANSACTION AMOUNT
            char *amount_str = strtok(NULL, ":");
            if (amount_str == NULL) {
                continue;
            }
            double amount = atof(amount_str);

            // CREATE TRANSACTION
            transaction_t transaction;
            transaction.name = strdup(transaction_name);
            transaction.amount = amount;

            // ADD TRANSACTION TO ACCOUNT
            add_transaction(&account, &transaction);
        }
    }

    // CLOSE FILE
    fclose(fp);

    // PRINT ACCOUNTS
    for (int i = 0; i < num_accounts; i++) {
        print_account(&accounts[i]);
    }

    return EXIT_SUCCESS;
}