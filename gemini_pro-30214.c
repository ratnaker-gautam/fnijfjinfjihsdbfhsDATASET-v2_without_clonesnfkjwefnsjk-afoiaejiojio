//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_ACCOUNTS 10

struct account {
    uint64_t balance;
    char name[32];
};

struct personal_finance_planner {
    struct account accounts[MAX_ACCOUNTS];
    uint8_t num_accounts;
};

void add_account(struct personal_finance_planner *planner, const char *name) {
    if (planner->num_accounts >= MAX_ACCOUNTS) {
        printf("Error: cannot add more accounts.\n");
        return;
    }

    strcpy(planner->accounts[planner->num_accounts].name, name);
    planner->accounts[planner->num_accounts].balance = 0;
    planner->num_accounts++;
}

void deposit(struct personal_finance_planner *planner, const char *name, uint64_t amount) {
    for (uint8_t i = 0; i < planner->num_accounts; i++) {
        if (strcmp(planner->accounts[i].name, name) == 0) {
            planner->accounts[i].balance += amount;
            return;
        }
    }

    printf("Error: account not found.\n");
}

void withdraw(struct personal_finance_planner *planner, const char *name, uint64_t amount) {
    for (uint8_t i = 0; i < planner->num_accounts; i++) {
        if (strcmp(planner->accounts[i].name, name) == 0) {
            if (planner->accounts[i].balance >= amount) {
                planner->accounts[i].balance -= amount;
                return;
            } else {
                printf("Error: insufficient funds.\n");
                return;
            }
        }
    }

    printf("Error: account not found.\n");
}

void print_balance(struct personal_finance_planner *planner, const char *name) {
    for (uint8_t i = 0; i < planner->num_accounts; i++) {
        if (strcmp(planner->accounts[i].name, name) == 0) {
            printf("%s: %lu\n", planner->accounts[i].name, planner->accounts[i].balance);
            return;
        }
    }

    printf("Error: account not found.\n");
}

int main() {
    struct personal_finance_planner planner;
    planner.num_accounts = 0;

    add_account(&planner, "Checking");
    add_account(&planner, "Savings");

    deposit(&planner, "Checking", 1000);
    deposit(&planner, "Savings", 2000);

    withdraw(&planner, "Checking", 500);

    print_balance(&planner, "Checking");
    print_balance(&planner, "Savings");

    return 0;
}