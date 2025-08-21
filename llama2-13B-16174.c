//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CUSTOMERS 100
#define MAX_ACCOUNTS 100
#define MIN_BALANCE 1000
#define INTEREST_RATE 5

// Structure to store customer information
typedef struct {
    char name[50];
    char address[100];
    int account_no;
    double balance;
} customer_t;

// Structure to store account information
typedef struct {
    int account_no;
    double balance;
} account_t;

// Global variables
customer_t customers[MAX_CUSTOMERS];
account_t accounts[MAX_ACCOUNTS];
int num_customers = 0;
int num_accounts = 0;

// Function to initialize the database
void init_db() {
    int i, j;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].balance = MIN_BALANCE;
        customers[i].name[0] = '\0';
        customers[i].address[0] = '\0';
    }

    for (j = 0; j < MAX_ACCOUNTS; j++) {
        accounts[j].balance = 0;
    }

    num_customers = 0;
    num_accounts = 0;
}

// Function to add a new customer
void add_customer(char *name, char *address) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (strcmp(customers[i].name, name) == 0) {
            printf("Customer already exists\n");
            return;
        }
    }

    strcpy(customers[num_customers].name, name);
    strcpy(customers[num_customers].address, address);
    num_customers++;
}

// Function to add a new account
void add_account(int account_no, double balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Maximum number of accounts reached\n");
        return;
    }

    accounts[num_accounts].account_no = account_no;
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

// Function to deposit money
void deposit(int account_no, double amount) {
    if (amount < 0) {
        printf("Invalid amount\n");
        return;
    }

    accounts[account_no].balance += amount;
}

// Function to withdraw money
void withdraw(int account_no, double amount) {
    if (amount < 0) {
        printf("Invalid amount\n");
        return;
    }

    if (accounts[account_no].balance - amount < 0) {
        printf("Insufficient balance\n");
        return;
    }

    accounts[account_no].balance -= amount;
}

// Function to provide a loan
void loan(int account_no, double amount) {
    if (amount < 0) {
        printf("Invalid amount\n");
        return;
    }

    if (accounts[account_no].balance - amount < 0) {
        printf("Insufficient balance\n");
        return;
    }

    accounts[account_no].balance -= amount;
}

// Function to calculate interest
void calculate_interest() {
    int i;
    for (i = 0; i < num_accounts; i++) {
        if (accounts[i].balance > 0) {
            accounts[i].balance += accounts[i].balance * INTEREST_RATE / 100;
        }
    }
}

int main() {
    srand(time(NULL));

    init_db();

    char name[50];
    char address[100];
    int account_no;
    double amount;

    printf("Welcome to the banking system\n");

    while (1) {
        printf("Enter the customer's name: ");
        fgets(name, 50, stdin);
        printf("Enter the customer's address: ");
        fgets(address, 100, stdin);

        add_customer(name, address);

        printf("Enter the account number: ");
        scanf("%d", &account_no);

        printf("Enter the amount to deposit: ");
        scanf("%lf", &amount);

        deposit(account_no, amount);

        printf("Enter the amount to withdraw: ");
        scanf("%lf", &amount);

        withdraw(account_no, amount);

        printf("Enter the amount to loan: ");
        scanf("%lf", &amount);

        loan(account_no, amount);

        calculate_interest();
    }

    return 0;
}