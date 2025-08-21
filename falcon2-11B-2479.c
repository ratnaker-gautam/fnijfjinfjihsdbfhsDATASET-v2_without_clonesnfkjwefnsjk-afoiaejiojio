//Falcon2-11B DATASET v1.0 Category: Mortgage Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Mortgage
{
    int principal;
    int interest;
    int term;
    int payment;
};

void initializeMortgage(struct Mortgage *m, int principal, int interest, int term)
{
    m->principal = principal;
    m->interest = interest;
    m->term = term;
    m->payment = 0;
}

void calculateMortgage(struct Mortgage *m, int *totalInterest)
{
    int i;
    int balance = m->principal;
    int interest = m->interest;
    int payment = m->payment;
    int totalPayment = 0;

    for (i = 1; i <= m->term; i++)
    {
        totalPayment += payment;
        balance -= payment;
        interest = balance * interest;
    }

    *totalInterest = totalPayment - balance;
}

int main()
{
    int principal = 100000;
    int interest = 0.05;
    int term = 30;

    struct Mortgage m;
    int totalInterest;

    initializeMortgage(&m, principal, interest, term);
    calculateMortgage(&m, &totalInterest);

    printf("Total interest paid over the term of the mortgage: $%.2f\n", totalInterest);

    return 0;
}