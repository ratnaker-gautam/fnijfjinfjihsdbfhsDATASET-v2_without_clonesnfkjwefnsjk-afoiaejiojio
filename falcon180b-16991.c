//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_NUMBER_OF_PAYMENTS 360
#define MAX_NUMBER_OF_LOANS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    double principal;
    double interestRate;
    int numberOfPayments;
    double monthlyPayment;
    double totalPayment;
} Loan;

void calculateLoan(Loan* loan) {
    double monthlyInterestRate = loan->interestRate / 1200;
    double payment = (loan->principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -loan->numberOfPayments));
    loan->monthlyPayment = payment;
    loan->totalPayment = payment * loan->numberOfPayments;
}

int main() {
    int numberOfLoans;
    scanf("%d", &numberOfLoans);

    Loan loans[MAX_NUMBER_OF_LOANS];
    for (int i = 0; i < numberOfLoans; i++) {
        printf("Enter loan %d details:\n", i+1);
        scanf("%s", loans[i].name);
        scanf("%lf", &loans[i].principal);
        scanf("%lf", &loans[i].interestRate);
        loans[i].numberOfPayments = MAX_NUMBER_OF_PAYMENTS;
        calculateLoan(&loans[i]);
    }

    printf("\nLoan details:\n");
    for (int i = 0; i < numberOfLoans; i++) {
        printf("Loan %d:\n", i+1);
        printf("Name: %s\n", loans[i].name);
        printf("Principal: $%.2f\n", loans[i].principal);
        printf("Interest rate: %.2f%%\n", loans[i].interestRate * 100);
        printf("Number of payments: %d\n", loans[i].numberOfPayments);
        printf("Monthly payment: $%.2f\n", loans[i].monthlyPayment);
        printf("Total payment: $%.2f\n", loans[i].totalPayment);
        printf("\n");
    }

    return 0;
}