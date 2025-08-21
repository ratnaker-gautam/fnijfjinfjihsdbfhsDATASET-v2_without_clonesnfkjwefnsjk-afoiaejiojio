//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNT_LENGTH 100
#define MAX_NAME_LENGTH 50
#define MAX_BALANCE_LENGTH 20
#define MAX_TRANSACTION_LENGTH 30

typedef struct {
    char account_number[MAX_ACCOUNT_LENGTH];
    char name[MAX_NAME_LENGTH];
    char balance[MAX_BALANCE_LENGTH];
} Account;

typedef struct {
    char transaction_date[MAX_TRANSACTION_LENGTH];
    char transaction_type[MAX_TRANSACTION_LENGTH];
    char transaction_amount[MAX_TRANSACTION_LENGTH];
} Transaction;

int main() {
    // Create an array of 10 accounts
    Account accounts[10];
    
    // Create an array of 10 transactions
    Transaction transactions[10];
    
    // Initialize the array elements with default values
    for (int i = 0; i < 10; i++) {
        strcpy(accounts[i].account_number, "000000000");
        strcpy(accounts[i].name, "John Doe");
        strcpy(accounts[i].balance, "0.00");
        
        strcpy(transactions[i].transaction_date, "2022-01-01");
        strcpy(transactions[i].transaction_type, "Deposit");
        strcpy(transactions[i].transaction_amount, "100.00");
    }
    
    // Print the account details
    for (int i = 0; i < 10; i++) {
        printf("Account Number: %s\n", accounts[i].account_number);
        printf("Name: %s\n", accounts[i].name);
        printf("Balance: %s\n", accounts[i].balance);
        printf("\n");
    }
    
    // Print the transaction details
    for (int i = 0; i < 10; i++) {
        printf("Transaction Date: %s\n", transactions[i].transaction_date);
        printf("Transaction Type: %s\n", transactions[i].transaction_type);
        printf("Transaction Amount: $%.2f\n", atof(transactions[i].transaction_amount));
        printf("\n");
    }
    
    return 0;
}