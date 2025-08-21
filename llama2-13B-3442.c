//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_ACCOUNTS 1000
#define MIN_BALANCE 1000
#define MAX_LOAN 50000

typedef struct {
    char name[50];
    int account_number;
    double balance;
} customer_t;

typedef struct {
    char account_number[10];
    double balance;
} account_t;

customer_t customers[MAX_CUSTOMERS];
account_t accounts[MAX_ACCOUNTS];

void init_database();
void deposit(customer_t *customer, double amount);
void withdraw(customer_t *customer, double amount);
void give_loan(customer_t *customer, double amount);
void pay_loan(customer_t *customer, double amount);

int main() {
    int i, j;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].balance = 0;
    }

    for (j = 0; j < MAX_ACCOUNTS; j++) {
        accounts[j].balance = 0;
    }

    init_database();

    customer_t *customer;
    double amount;

    printf("Welcome to the banking system!\n");

    while (1) {
        printf("Enter your name: ");
        scanf("%s", customers[0].name);

        printf("Enter your account number: ");
        scanf("%d", &customers[0].account_number);

        printf("Enter the amount to deposit: ");
        scanf("%lf", &amount);

        deposit(&customers[0], amount);

        printf("Your current balance is: %lf\n", customers[0].balance);

        printf("Enter the amount to withdraw: ");
        scanf("%lf", &amount);

        withdraw(&customers[0], amount);

        printf("Your current balance is: %lf\n", customers[0].balance);

        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &amount);

        if (amount != 'y') {
            break;
        }
    }

    return 0;
}

void init_database() {
    int i, j;

    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].balance = 0;
    }

    for (j = 0; j < MAX_ACCOUNTS; j++) {
        accounts[j].balance = 0;
    }
}

void deposit(customer_t *customer, double amount) {
    int account_number = customer->account_number;
    double balance = customer->balance;

    if (balance + amount > MIN_BALANCE) {
        accounts[account_number].balance += amount;
        customer->balance += amount;
        printf("Deposit successful! Your new balance is: %lf\n", customer->balance);
    } else {
        printf("Insufficient balance! Please deposit more money.\n");
    }
}

void withdraw(customer_t *customer, double amount) {
    int account_number = customer->account_number;
    double balance = customer->balance;

    if (balance - amount >= MIN_BALANCE) {
        accounts[account_number].balance -= amount;
        customer->balance -= amount;
        printf("Withdrawal successful! Your new balance is: %lf\n", customer->balance);
    } else {
        printf("Insufficient balance! Please withdraw less money.\n");
    }
}

void give_loan(customer_t *customer, double amount) {
    int account_number = customer->account_number;
    double balance = customer->balance;

    if (balance + amount > MAX_LOAN) {
        printf("Sorry, you have reached the maximum loan amount!\n");
    } else {
        accounts[account_number].balance += amount;
        customer->balance += amount;
        printf("Loan successful! Your new balance is: %lf\n", customer->balance);
    }
}

void pay_loan(customer_t *customer, double amount) {
    int account_number = customer->account_number;
    double balance = customer->balance;

    if (balance - amount > 0) {
        accounts[account_number].balance -= amount;
        customer->balance -= amount;
        printf("Loan paid off! Your new balance is: %lf\n", customer->balance);
    } else {
        printf("Insufficient balance! Please pay more money to pay off the loan.\n");
    }
}