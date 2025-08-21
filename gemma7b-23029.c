//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define NUM_RECORDS 10

typedef struct Record
{
    char name[20];
    int account_no;
    double balance;
} Record;

Record records[NUM_RECORDS];

void deposit(int account_no, double amount)
{
    int i = 0;
    for (i = 0; i < NUM_RECORDS; i++)
    {
        if (records[i].account_no == account_no)
        {
            records[i].balance += amount;
            break;
        }
    }

    if (i == NUM_RECORDS)
    {
        printf("Error: Account not found.\n");
    }
}

void withdraw(int account_no, double amount)
{
    int i = 0;
    for (i = 0; i < NUM_RECORDS; i++)
    {
        if (records[i].account_no == account_no)
        {
            if (records[i].balance >= amount)
            {
                records[i].balance -= amount;
                break;
            }
            else
            {
                printf("Error: Insufficient funds.\n");
            }
        }
    }

    if (i == NUM_RECORDS)
    {
        printf("Error: Account not found.\n");
    }
}

void print_records()
{
    int i = 0;
    for (i = 0; i < NUM_RECORDS; i++)
    {
        printf("Name: %s, Account No: %d, Balance: %.2lf\n", records[i].name, records[i].account_no, records[i].balance);
    }
}

int main()
{
    deposit(1234, 100);
    deposit(5678, 200);
    withdraw(1234, 50);
    withdraw(5678, 100);
    print_records();

    return 0;
}