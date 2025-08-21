//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 20
#define MAX_NAME_LEN 30
#define MAX_AMOUNT 10000.0

struct Transaction {
    char name[MAX_NAME_LEN];
    float amount;
    int category;
    time_t time;
};

struct Category {
    char name[MAX_NAME_LEN];
    int id;
};

struct Category categories[MAX_CATEGORIES] = {
    {"Food", 1},
    {"Housing", 2},
    {"Transportation", 3},
    {"Utilities", 4},
    {"Entertainment", 5},
    {"Health", 6},
    {"Personal Care", 7},
    {"Gifts", 8},
    {"Debts", 9},
    {"Savings", 10},
    {"Investments", 11},
    {"Insurance", 12},
    {"Education", 13},
    {"Other Income", 14},
    {"Other Expenses", 15},
    {"Miscellaneous", 16},
    {"Taxes", 17},
    {"Retirement", 18},
    {"Travel", 19}
};

struct Transaction transactions[MAX_TRANSACTIONS];
int numTransactions = 0;
int numCategories = sizeof(categories) / sizeof(categories[0]);

void printBanner() {
    printf("\n");
    printf("**************************************************\n");
    printf("*                                                *\n");
    printf("*   RETRO PERSONAL FINANCE PLANNER                *\n");
    printf("*                                                *\n");
    printf("**************************************************\n");
}

void printCategories() {
    int i;

    printf("\n");
    printf("Category ID\tCategory Name\n");

    for (i = 0; i < numCategories; i++) {
        printf("%d\t%s\n", categories[i].id, categories[i].name);
    }
}

void addTransaction(char* name, float amount, int category) {
    if (numTransactions >= MAX_TRANSACTIONS) {
        printf("\nError: Maximum number of transactions reached.\n");
        return;
    }

    strcpy(transactions[numTransactions].name, name);
    transactions[numTransactions].amount = amount;
    transactions[numTransactions].category = category;
    transactions[numTransactions].time = time(NULL);

    numTransactions++;
}

void printTransactions() {
    int i;

    printf("\n");
    printf("Transaction ID\tName\t\tAmount\tCategory\tDate\n");

    for (i = 0; i < numTransactions; i++) {
        printf("%d\t%s\t%.2f\t%s\t%s\n", i + 1, transactions[i].name, transactions[i].amount, categories[transactions[i].category].name, ctime(&transactions[i].time));
    }
}

int main() {
    char name[MAX_NAME_LEN];
    float amount;
    int category;
    int choice;

    printBanner();

    while (1) {
        printCategories();
        printf("\n");
        printf("Enter your choice: 1 - Add Transaction, 2 - View Transactions, 0 - Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter amount: ");
                scanf("%f", &amount);
                printf("Enter category ID: ");
                scanf("%d", &category);

                addTransaction(name, amount, category);
                break;

            case 2:
                printTransactions();
                break;

            case 0:
                printf("\nGoodbye!\n");
                exit(0);

            default:
                printf("\nInvalid choice.\n");
        }
    }

    return 0;
}