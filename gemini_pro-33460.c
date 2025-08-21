//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the main structure for storing financial data
typedef struct {
    char name[50];
    double balance;
    char type[20];
} account;

// Define an array of accounts
account accounts[10];
int num_accounts = 0;

// Function to add a new account
void add_account(char *name, double balance, char *type) {
    if (num_accounts >= 10) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    strcpy(accounts[num_accounts].type, type);
    num_accounts++;
}

// Function to print the list of accounts
void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("  - %s: $%.2f (%s)\n", accounts[i].name, accounts[i].balance, accounts[i].type);
    }
}

// Function to get the total balance of all accounts
double get_total_balance() {
    double total = 0;
    for (int i = 0; i < num_accounts; i++) {
        total += accounts[i].balance;
    }
    return total;
}

// Function to get the balance of a specific account
double get_account_balance(char *name) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return accounts[i].balance;
        }
    }
    return 0;
}

// Function to withdraw money from an account
void withdraw_money(char *name, double amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            if (amount > accounts[i].balance) {
                printf("Error: Insufficient funds.\n");
                return;
            }
            accounts[i].balance -= amount;
            printf("Withdrew $%.2f from %s.\n", amount, name);
            return;
        }
    }
    printf("Error: Account not found.\n");
}

// Function to deposit money into an account
void deposit_money(char *name, double amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            accounts[i].balance += amount;
            printf("Deposited $%.2f into %s.\n", amount, name);
            return;
        }
    }
    printf("Error: Account not found.\n");
}

// Function to print the menu
void print_menu() {
    printf("\nPersonal Finance Planner\n");
    printf("1. Add account\n");
    printf("2. Print accounts\n");
    printf("3. Get total balance\n");
    printf("4. Get account balance\n");
    printf("5. Withdraw money\n");
    printf("6. Deposit money\n");
    printf("7. Exit\n");
    printf("Enter your choice: ");
}

// Function to get the user's choice
int get_choice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

// Main function
int main() {
    // Add some sample accounts
    add_account("Checking", 1000, "checking");
    add_account("Savings", 2000, "savings");
    add_account("Credit Card", -100, "credit card");

    // Print the menu and get the user's choice
    int choice;
    do {
        print_menu();
        choice = get_choice();

        // Perform the selected action
        switch (choice) {
            case 1:
                // Add a new account
                char name[50];
                double balance;
                char type[20];
                printf("Enter account name: ");
                scanf("%s", name);
                printf("Enter account balance: ");
                scanf("%lf", &balance);
                printf("Enter account type: ");
                scanf("%s", type);
                add_account(name, balance, type);
                break;
            case 2:
                // Print the list of accounts
                print_accounts();
                break;
            case 3:
                // Get the total balance of all accounts
                printf("Total balance: $%.2f\n", get_total_balance());
                break;
            case 4:
                // Get the balance of a specific account
                char account_name[50];
                printf("Enter account name: ");
                scanf("%s", account_name);
                printf("Balance: $%.2f\n", get_account_balance(account_name));
                break;
            case 5:
                // Withdraw money from an account
                char withdraw_name[50];
                double withdraw_amount;
                printf("Enter account name: ");
                scanf("%s", withdraw_name);
                printf("Enter amount to withdraw: ");
                scanf("%lf", &withdraw_amount);
                withdraw_money(withdraw_name, withdraw_amount);
                break;
            case 6:
                // Deposit money into an account
                char deposit_name[50];
                double deposit_amount;
                printf("Enter account name: ");
                scanf("%s", deposit_name);
                printf("Enter amount to deposit: ");
                scanf("%lf", &deposit_amount);
                deposit_money(deposit_name, deposit_amount);
                break;
        }
    } while (choice != 7);

    return 0;
}