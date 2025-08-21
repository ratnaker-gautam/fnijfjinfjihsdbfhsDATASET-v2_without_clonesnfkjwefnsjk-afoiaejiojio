//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

typedef struct Account
{
    int account_no;
    char name[20];
    float balance;
} Account;

Account accounts[MAX];

void createAccount(int account_no, char *name, float balance)
{
    accounts[account_no].account_no = account_no;
    strcpy(accounts[account_no].name, name);
    accounts[account_no].balance = balance;
}

void deposit(int account_no, float amount)
{
    accounts[account_no].balance += amount;
}

void withdraw(int account_no, float amount)
{
    if (accounts[account_no].balance - amount >= 0)
    {
        accounts[account_no].balance -= amount;
    }
    else
    {
        printf("Insufficient funds.\n");
    }
}

void transfer(int from_account, int to_account, float amount)
{
    if (accounts[from_account].balance - amount >= 0)
    {
        accounts[from_account].balance -= amount;
        accounts[to_account].balance += amount;
    }
    else
    {
        printf("Insufficient funds.\n");
    }
}

int main()
{
    createAccount(1, "John Doe", 1000);
    createAccount(2, "Jane Doe", 2000);
    deposit(1, 500);
    withdraw(2, 300);
    transfer(1, 2, 200);

    for (int i = 0; i < MAX; i++)
    {
        if (accounts[i].account_no)
        {
            printf("Account No: %d, Name: %s, Balance: %.2f\n", accounts[i].account_no, accounts[i].name, accounts[i].balance);
        }
    }

    return 0;
}