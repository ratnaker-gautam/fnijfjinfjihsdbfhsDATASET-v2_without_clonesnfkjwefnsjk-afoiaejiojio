//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 100

typedef struct Customer
{
    char name[50];
    int account_no;
    double balance;
} Customer;

Customer customers[MAX_CUSTOMERS];

void deposit(int account_no, double amount)
{
    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (customers[i].account_no == account_no)
        {
            customers[i].balance += amount;
            break;
        }
    }
}

void withdraw(int account_no, double amount)
{
    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (customers[i].account_no == account_no)
        {
            if (customers[i].balance >= amount)
            {
                customers[i].balance -= amount;
                break;
            }
        }
    }
}

void transfer(int account_no_from, int account_no_to, double amount)
{
    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (customers[i].account_no == account_no_from)
        {
            customers[i].balance -= amount;
            break;
        }
    }

    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (customers[i].account_no == account_no_to)
        {
            customers[i].balance += amount;
            break;
        }
    }
}

int main()
{
    deposit(123, 500);
    withdraw(123, 200);
    transfer(123, 456, 100);

    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        printf("%s, %d, %lf\n", customers[i].name, customers[i].account_no, customers[i].balance);
    }

    return 0;
}