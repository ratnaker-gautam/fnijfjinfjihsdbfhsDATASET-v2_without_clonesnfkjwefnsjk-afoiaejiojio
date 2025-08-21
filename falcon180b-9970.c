//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define MAX_TRANSACTIONS 1000
#define MAX_CUSTOMER_NAME 50
#define MAX_ACCOUNT_NUMBER 10

typedef struct {
    char name[MAX_CUSTOMER_NAME];
    int account_number;
    float balance;
} Customer;

typedef struct {
    int account_number;
    char type;
    float amount;
    char description[100];
} Transaction;

Customer customers[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_customers, num_transactions;

void init() {
    num_customers = 0;
    num_transactions = 0;
}

int add_customer(char *name, int account_number) {
    Customer *customer = &customers[num_customers];
    strncpy(customer->name, name, MAX_CUSTOMER_NAME);
    customer->account_number = account_number;
    customer->balance = 0.0;
    num_customers++;
    return 0;
}

int add_transaction(int account_number, char type, float amount, char *description) {
    Transaction *transaction = &transactions[num_transactions];
    transaction->account_number = account_number;
    transaction->type = type;
    transaction->amount = amount;
    strncpy(transaction->description, description, 100);
    num_transactions++;
    return 0;
}

int display_customers() {
    printf("Customer Name\tAccount Number\tBalance\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%s\t%d\t%.2f\n", customers[i].name, customers[i].account_number, customers[i].balance);
    }
    return 0;
}

int display_transactions() {
    printf("Account Number\tType\tAmount\tDescription\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%d\t%c\t%.2f\t%s\n", transactions[i].account_number, transactions[i].type, transactions[i].amount, transactions[i].description);
    }
    return 0;
}

int main() {
    init();
    add_customer("John Doe", 123456);
    add_customer("Jane Smith", 789012);
    add_transaction(123456, 'D', 1000.00, "Deposit");
    add_transaction(789012, 'W', 500.00, "Withdrawal");
    display_customers();
    display_transactions();
    return 0;
}