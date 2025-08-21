//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    char name[50];
    float amount;
    float interest_rate;
    int term;
} Loan;

typedef struct {
    char name[50];
    float amount;
    float interest_rate;
} Savings;

void print_loan(Loan loan) {
    printf("Loan Name: %s\n", loan.name);
    printf("Loan Amount: $%.2f\n", loan.amount);
    printf("Interest Rate: %.2f%%\n", loan.interest_rate);
    printf("Loan Term: %d months\n", loan.term);
}

void print_savings(Savings savings) {
    printf("Savings Name: %s\n", savings.name);
    printf("Savings Amount: $%.2f\n", savings.amount);
    printf("Interest Rate: %.2f%%\n", savings.interest_rate);
}

int main() {
    Loan loan1 = {"Car Loan", 15000.00, 4.50, 60};
    Loan loan2 = {"Student Loan", 25000.00, 6.00, 120};
    Savings savings1 = {"Emergency Fund", 5000.00, 2.00};
    Savings savings2 = {"Vacation Fund", 10000.00, 2.50};

    printf("Loan 1:\n");
    print_loan(loan1);

    printf("\nLoan 2:\n");
    print_loan(loan2);

    printf("\nSavings 1:\n");
    print_savings(savings1);

    printf("\nSavings 2:\n");
    print_savings(savings2);

    return 0;
}