//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 50

typedef struct {
    char description[50];
    float amount;
    int date;
} Transaction;

typedef struct {
    Transaction transactions[MAX_TRANSACTIONS];
    float current_balance;
    int num_transactions;
} Planner;

void add_transaction(Planner *planner, const char *description, float amount) {
    if (planner->num_transactions < MAX_TRANSACTIONS) {
        strcpy(planner->transactions[planner->num_transactions].description, description);
        planner->transactions[planner->num_transactions].amount = amount;
        planner->transactions[planner->num_transactions].date = get_current_date();
        planner->num_transactions++;
        planner->current_balance += amount;
    } else {
        printf("Error: Max number of transactions reached.\n");
    }
}

int get_current_date() {
    // Implement your date generation logic here
    // For simplicity, we will assume that the current date is always 1
    return 1;
}

void display_current_balance(Planner planner) {
    printf("Current balance: %.2f\n", planner.current_balance);
}

void display_transactions(Planner planner) {
    printf("\nTransactions history:\n");
    for (int i = 0; i < planner.num_transactions; i++) {
        printf("%d. %s: %.2f\n", i + 1, planner.transactions[i].description, planner.transactions[i].amount);
    }
}

int main() {
    Planner my_planner = {0};

    add_transaction(&my_planner, "Groceries", 35.50);
    add_transaction(&my_planner, "Rent", 1000.00);
    add_transaction(&my_planner, "Utilities", 50.00);

    display_current_balance(my_planner);
    display_transactions(my_planner);

    return 0;
}