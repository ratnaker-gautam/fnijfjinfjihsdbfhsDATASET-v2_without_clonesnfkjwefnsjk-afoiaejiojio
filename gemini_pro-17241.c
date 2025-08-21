//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    double amount;
    char date[11];
} transaction_t;

typedef struct {
    char name[50];
    transaction_t transactions[MAX_TRANSACTIONS];
    int num_transactions;
} category_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_transactions = 0;
    num_categories++;
}

void add_transaction(char *category, char *name, double amount, char *date) {
    int i;

    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            if (categories[i].num_transactions >= MAX_TRANSACTIONS) {
                printf("Error: Too many transactions in category %s.\n", category);
                return;
            }

            strcpy(categories[i].transactions[categories[i].num_transactions].name, name);
            categories[i].transactions[categories[i].num_transactions].amount = amount;
            strcpy(categories[i].transactions[categories[i].num_transactions].date, date);
            categories[i].num_transactions++;

            return;
        }
    }

    printf("Error: Category %s not found.\n", category);
}

void print_categories() {
    int i, j;

    for (i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].name);
        for (j = 0; j < categories[i].num_transactions; j++) {
            printf("\t%s: %f (%s)\n", categories[i].transactions[j].name, categories[i].transactions[j].amount, categories[i].transactions[j].date);
        }
    }
}

int main() {
    add_category("Food");
    add_category("Entertainment");
    add_category("Transportation");

    add_transaction("Food", "Groceries", 100.00, "2023-01-01");
    add_transaction("Food", "Restaurant", 50.00, "2023-01-02");
    add_transaction("Entertainment", "Movie", 20.00, "2023-01-03");
    add_transaction("Transportation", "Gas", 50.00, "2023-01-04");

    print_categories();

    return 0;
}