//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 10

typedef struct {
    char *name;
    float amount;
    char *category;
} transaction_t;

typedef struct {
    char *name;
    float balance;
    transaction_t *transactions[MAX_TRANSACTIONS];
    int num_transactions;
} account_t;

typedef struct {
    char *name;
    float budget;
    float actual;
} category_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

account_t accounts[10];
int num_accounts;

pthread_mutex_t accounts_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t categories_lock = PTHREAD_MUTEX_INITIALIZER;

void *transaction_thread(void *arg) {
    transaction_t *transaction = (transaction_t *)arg;
    pthread_mutex_lock(&accounts_lock);
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, transaction->category) == 0) {
            accounts[i].balance += transaction->amount;
            accounts[i].transactions[accounts[i].num_transactions++] = transaction;
            break;
        }
    }
    pthread_mutex_unlock(&accounts_lock);
    return NULL;
}

void *budget_thread(void *arg) {
    category_t *category = (category_t *)arg;
    pthread_mutex_lock(&categories_lock);
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category->name) == 0) {
            categories[i].actual += category->budget;
            break;
        }
    }
    pthread_mutex_unlock(&categories_lock);
    return NULL;
}

int main() {
    // Initialize accounts
    accounts[0] = (account_t){"Checking", 1000.00};
    accounts[1] = (account_t){"Savings", 2000.00};
    num_accounts = 2;

    // Initialize categories
    categories[0] = (category_t){"Groceries", 200.00, 0.00};
    categories[1] = (category_t){"Entertainment", 100.00, 0.00};
    num_categories = 2;

    // Create transactions
    transaction_t transactions[] = {
        {"Groceries", -50.00, "Groceries"},
        {"Entertainment", -20.00, "Entertainment"},
        {"Checking", 100.00, "Checking"},
        {"Savings", -50.00, "Savings"},
    };

    // Create threads for transactions
    pthread_t transaction_threads[4];
    for (int i = 0; i < 4; i++) {
        pthread_create(&transaction_threads[i], NULL, transaction_thread, &transactions[i]);
    }

    // Join transaction threads
    for (int i = 0; i < 4; i++) {
        pthread_join(transaction_threads[i], NULL);
    }

    // Create threads for budgets
    pthread_t budget_threads[2];
    for (int i = 0; i < 2; i++) {
        pthread_create(&budget_threads[i], NULL, budget_thread, &categories[i]);
    }

    // Join budget threads
    for (int i = 0; i < 2; i++) {
        pthread_join(budget_threads[i], NULL);
    }

    // Print account balances
    printf("Account balances:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("  %s: %.2f\n", accounts[i].name, accounts[i].balance);
    }

    // Print category actuals
    printf("Category actuals:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("  %s: %.2f\n", categories[i].name, categories[i].actual);
    }

    return 0;
}