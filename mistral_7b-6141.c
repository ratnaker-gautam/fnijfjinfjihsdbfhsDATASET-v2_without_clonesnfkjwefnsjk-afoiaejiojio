//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 20
#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 50
#define MIN_BALANCE 0.0

typedef struct {
    char name[MAX_NAME_LENGTH];
    double current_balance;
    double income;
    double expense;
} Account;

typedef struct {
    char category_name[MAX_NAME_LENGTH];
    Account account;
} Category;

Category categories[MAX_CATEGORIES];
int num_categories = 0;

void init_categories() {
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        strcpy(categories[i].category_name, "Unnamed Category");
        categories[i].account.current_balance = MIN_BALANCE;
    }
}

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }
    strcpy(categories[num_categories].category_name, name);
    init_account(&categories[num_categories].account);
    num_categories++;
}

void init_account(Account *account) {
    account->current_balance = MIN_BALANCE;
    account->income = 0.0;
    account->expense = 0.0;
}

void add_transaction(int category_index, double amount, char *transaction_type) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category index.\n");
        return;
    }
    if (transaction_type[0] == 'I') {
        categories[category_index].account.income += amount;
        categories[category_index].account.current_balance += amount;
    } else {
        categories[category_index].account.expense += amount;
        categories[category_index].account.current_balance -= amount;
    }
}

void display_category(int category_index) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category index.\n");
        return;
    }
    printf("\nCategory: %s\n", categories[category_index].category_name);
    printf("Current Balance: $%.2f\n", categories[category_index].account.current_balance);
    printf("Income: $%.2f\n", categories[category_index].account.income);
    printf("Expense: $%.2f\n", categories[category_index].account.expense);
}

int main() {
    init_categories();

    add_category("Food");
    add_category("Housing");
    add_category("Transportation");

    add_transaction(0, 50.0, "Groceries");
    add_transaction(1, 1000.0, "Rent");
    add_transaction(2, 50.0, "Gasoline");

    display_category(0);
    display_category(1);
    display_category(2);

    return 0;
}