//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char name[50];
    float income;
    float expenses;
    float savings;
} Account;

int main() {
    // Create an array of accounts
    Account accounts[3];
    
    // Initialize the accounts
    for (int i = 0; i < 3; i++) {
        strcpy(accounts[i].name, "Account ");
        accounts[i].income = 1000.0;
        accounts[i].expenses = 800.0;
        accounts[i].savings = 200.0;
    }
    
    // Print the account names
    for (int i = 0; i < 3; i++) {
        printf("%s\n", accounts[i].name);
    }
    
    // Simulate transactions
    for (int i = 0; i < 10; i++) {
        srand(time(NULL));
        int account = rand() % 3;
        float income = 1000.0 + (rand() % 1000);
        float expenses = 800.0 + (rand() % 1000);
        float savings = 200.0 + (rand() % 1000);
        accounts[account].income += income;
        accounts[account].expenses += expenses;
        accounts[account].savings += savings;
    }
    
    // Print the updated account balances
    for (int i = 0; i < 3; i++) {
        printf("Account %s:\n", accounts[i].name);
        printf("Income: %.2f\n", accounts[i].income);
        printf("Expenses: %.2f\n", accounts[i].expenses);
        printf("Savings: %.2f\n", accounts[i].savings);
        printf("\n");
    }
    
    return 0;
}