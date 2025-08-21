//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_CATEGORIES 50
#define MAX_TRANSACTIONS 1000
#define MAX_CATEGORY_NAME_LENGTH 50
#define MAX_TRANSACTION_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    int count;
} Category;

typedef struct {
    char description[MAX_TRANSACTION_DESCRIPTION_LENGTH];
    char category[MAX_CATEGORY_NAME_LENGTH];
    float amount;
    time_t date;
} Transaction;

int main() {
    srand(time(NULL));
    int numCategories = rand() % MAX_CATEGORIES + 1;
    Category categories[numCategories];
    for (int i = 0; i < numCategories; i++) {
        categories[i].name[0] = '\0';
        categories[i].count = 0;
    }
    int numTransactions = rand() % MAX_TRANSACTIONS + 1;
    Transaction transactions[numTransactions];
    for (int i = 0; i < numTransactions; i++) {
        transactions[i].description[0] = '\0';
        transactions[i].category[0] = '\0';
        transactions[i].amount = 0.0;
        transactions[i].date = 0;
    }
    FILE *fp = fopen("expenses.txt", "w");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }
    fprintf(fp, "Categories:\n");
    for (int i = 0; i < numCategories; i++) {
        fprintf(fp, "%d. %s\n", i + 1, categories[i].name);
    }
    fprintf(fp, "\nTransactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        fprintf(fp, "%d. %s - $%.2f - %s - %s\n", i + 1, transactions[i].description, transactions[i].amount, transactions[i].category, ctime(&transactions[i].date));
    }
    fclose(fp);
    return 0;
}