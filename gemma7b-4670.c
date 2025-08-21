//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 10

typedef struct Record
{
    char name[20];
    int account_no;
    double balance;
} Record;

Record records[MAX_RECORDS];

void deposit(int acc_no, double amount)
{
    for (int i = 0; i < MAX_RECORDS; i++)
    {
        if (records[i].account_no == acc_no)
        {
            records[i].balance += amount;
            break;
        }
    }
}

void withdraw(int acc_no, double amount)
{
    for (int i = 0; i < MAX_RECORDS; i++)
    {
        if (records[i].account_no == acc_no)
        {
            if (amount <= records[i].balance)
            {
                records[i].balance -= amount;
                break;
            }
        }
    }
}

void transfer(int from_acc, int to_acc, double amount)
{
    deposit(to_acc, amount);
    withdraw(from_acc, amount);
}

void print_records()
{
    for (int i = 0; i < MAX_RECORDS; i++)
    {
        printf("%s, %d, %.2lf\n", records[i].name, records[i].account_no, records[i].balance);
    }
}

int main()
{
    deposit(123, 100);
    deposit(456, 200);
    withdraw(123, 50);
    transfer(123, 456, 25);
    print_records();

    return 0;
}