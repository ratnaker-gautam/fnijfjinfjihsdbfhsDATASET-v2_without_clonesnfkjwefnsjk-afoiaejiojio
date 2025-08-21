//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ACCOUNTS 10
#define MAX_CATEGORIES 20
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    int balance;
} Account;

typedef struct {
    char name[50];
    int category;
} Category;

typedef struct {
    char description[100];
    int amount;
    int category;
} Transaction;

int main() {
    srand(time(NULL));

    Account accounts[MAX_ACCOUNTS];
    Category categories[MAX_CATEGORIES];
    Transaction transactions[MAX_TRANSACTIONS];

    int num_accounts = 0;
    int num_categories = 0;
    int num_transactions = 0;

    while (num_accounts < MAX_ACCOUNTS) {
        int balance = rand() % 1000;
        char name[50];
        sprintf(name, "Account %d", num_accounts + 1);
        accounts[num_accounts] = (Account) {.name = name,.balance = balance };
        num_accounts++;
    }

    while (num_categories < MAX_CATEGORIES) {
        int category = rand() % 100;
        char name[50];
        sprintf(name, "Category %d", num_categories + 1);
        categories[num_categories] = (Category) {.name = name,.category = category };
        num_categories++;
    }

    while (num_transactions < MAX_TRANSACTIONS) {
        int amount = rand() % 1000;
        int category = rand() % MAX_CATEGORIES;
        char description[100];
        sprintf(description, "Transaction %d", num_transactions + 1);
        transactions[num_transactions] = (Transaction) {.description = description,.amount = amount,.category = category };
        num_transactions++;
    }

    // TODO: Implement personal finance planner logic here

    return 0;
}