//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 20
#define MAX_BUDGET_ITEMS 20

typedef struct {
    char name[50];
    int balance;
    char currency[10];
} Account;

typedef struct {
    int id;
    char description[100];
    char category[50];
    double amount;
    time_t date;
} Transaction;

typedef struct {
    char name[50];
    Account *account;
} Category;

typedef struct {
    char name[50];
    double amount;
} BudgetItem;

int main() {
    srand(time(0));
    int numAccounts = rand() % MAX_ACCOUNTS + 1;
    Account accounts[numAccounts];
    for (int i = 0; i < numAccounts; i++) {
        accounts[i].balance = rand() % 1000000;
        strcpy(accounts[i].currency, "USD");
        sprintf(accounts[i].name, "Account %d", i + 1);
    }

    int numTransactions = rand() % MAX_TRANSACTIONS + 1;
    Transaction transactions[numTransactions];
    for (int i = 0; i < numTransactions; i++) {
        transactions[i].id = i + 1;
        strcpy(transactions[i].category, "Uncategorized");
        strcpy(transactions[i].description, "Transaction ");
        sprintf(transactions[i].description + strlen(transactions[i].description), "%d", i + 1);
        transactions[i].amount = rand() % 1000000;
        transactions[i].date = time(0);
    }

    int numCategories = rand() % MAX_CATEGORIES + 1;
    Category categories[numCategories];
    for (int i = 0; i < numCategories; i++) {
        strcpy(categories[i].name, "Category ");
        sprintf(categories[i].name + strlen(categories[i].name), "%d", i + 1);
        categories[i].account = &accounts[0];
    }

    int numBudgetItems = rand() % MAX_BUDGET_ITEMS + 1;
    BudgetItem budgetItems[numBudgetItems];
    for (int i = 0; i < numBudgetItems; i++) {
        strcpy(budgetItems[i].name, "Budget Item ");
        sprintf(budgetItems[i].name + strlen(budgetItems[i].name), "%d", i + 1);
        budgetItems[i].amount = rand() % 1000000;
    }

    return 0;
}