//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_ACCOUNTS 10

// Struct for a single account
typedef struct {
    char name[50];
    float balance;
} Account;

// Struct for multiple accounts
typedef struct {
    Account accounts[MAX_ACCOUNTS];
    int num_accounts;
} Planner;

// Function to initialize a planner with default values
void initPlanner(Planner *planner) {
    planner->num_accounts = 0;
}

// Function to add an account to the planner
void addAccount(Planner *planner, char *name, float balance) {
    if (planner->num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    strcpy(planner->accounts[planner->num_accounts].name, name);
    planner->accounts[planner->num_accounts].balance = balance;
    planner->num_accounts++;
}

// Function to display all accounts in the planner
void displayAccounts(Planner *planner) {
    printf("Accounts:\n");
    for (int i = 0; i < planner->num_accounts; i++) {
        printf("%s: $%.2f\n", planner->accounts[i].name, planner->accounts[i].balance);
    }
}

// Function to transfer money between two accounts
void transferMoney(Planner *planner, char *from_name, char *to_name, float amount) {
    for (int i = 0; i < planner->num_accounts; i++) {
        if (strcmp(planner->accounts[i].name, from_name) == 0) {
            if (planner->accounts[i].balance >= amount) {
                planner->accounts[i].balance -= amount;
                for (int j = 0; j < planner->num_accounts; j++) {
                    if (strcmp(planner->accounts[j].name, to_name) == 0) {
                        planner->accounts[j].balance += amount;
                        printf("%s transferred $%.2f to %s.\n", from_name, amount, to_name);
                        return;
                    }
                }
            } else {
                printf("%s does not have enough funds for the transfer.\n", from_name);
            }
            return;
        }
    }
    printf("One or both accounts not found.\n");
}

// Main function
int main() {
    Planner planner;
    initPlanner(&planner);

    addAccount(&planner, "Romeo's Account", 1000.00);
    addAccount(&planner, "Juliet's Account", 2000.00);

    displayAccounts(&planner);

    transferMoney(&planner, "Romeo's Account", "Juliet's Account", 500.00);

    displayAccounts(&planner);

    return 0;
}