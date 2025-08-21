//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LOAN_AMOUNT 1000000
#define MAX_LOAN_TERM 30

struct Loan {
    double amount;
    double interest_rate;
    int term;
};

double calculate_monthly_payment(double loan_amount, double interest_rate, int term) {
    double monthly_rate = interest_rate / 12.0;
    double factor = pow(1 + monthly_rate, term);
    double payment = (monthly_rate * factor) * loan_amount;
    return payment;
}

double calculate_total_cost(double loan_amount, double interest_rate, int term) {
    double monthly_rate = interest_rate / 12.0;
    double factor = pow(1 + monthly_rate, term);
    double total_cost = (monthly_rate * factor) * loan_amount;
    return total_cost;
}

int main() {
    int choice;
    double loan_amount, interest_rate, term;
    struct Loan loan;

    do {
        printf("Welcome to the Mortgage Calculator\n");
        printf("Please enter your loan amount: ");
        scanf("%lf", &loan_amount);

        printf("Please enter your interest rate: ");
        scanf("%lf", &interest_rate);

        printf("Please enter your loan term (in years): ");
        scanf("%d", &term);

        if (loan_amount > MAX_LOAN_AMOUNT || term > MAX_LOAN_TERM) {
            printf("Invalid input. Please try again.\n");
        } else {
            loan.amount = loan_amount;
            loan.interest_rate = interest_rate;
            loan.term = term;

            printf("Monthly Payment: $%.2f\n", calculate_monthly_payment(loan_amount, interest_rate, term));
            printf("Total Cost: $%.2f\n", calculate_total_cost(loan_amount, interest_rate, term));

            printf("Would you like to calculate another loan? (y/n): ");
            scanf(" %c", &choice);
        }
    } while (choice == 'y' || choice == 'Y');

    return 0;
}