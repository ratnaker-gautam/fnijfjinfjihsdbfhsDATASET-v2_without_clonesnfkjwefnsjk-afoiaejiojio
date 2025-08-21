//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct LoanInfo {
    double principal;
    double interest_rate;
    int loan_term;
} Loan;

void calculate_monthly_payment(Loan *loan, double *monthly_payment) {
    *monthly_payment = loan->principal * pow(1 + loan->interest_rate / 12, loan->loan_term * 12) / (pow(1 + loan->interest_rate / 12, loan->loan_term * 12) - 1);
}

int main() {
    Loan loan;
    double monthly_payment, total_payments = 0, total_interest = 0;
    char input[10];

    printf("Welcome to the FutureMortgage Calculator!\n");

    while (1) {
        printf("Please enter the loan amount: $");
        fgets(input, sizeof(input), stdin);
        loan.principal = strtod(input, NULL);

        if (feof(stdin)) {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        while (1) {
            printf("Please enter the interest rate (as a percentage): ");
            fgets(input, sizeof(input), stdin);
            loan.interest_rate = strtod(input, NULL) / 100.0;

            if (loan.interest_rate <= 0) {
                printf("Invalid interest rate. Please enter a positive number.\n");
                continue;
            }

            break;
        }

        while (1) {
            printf("Please enter the loan term (in years): ");
            fgets(input, sizeof(input), stdin);
            loan.loan_term = atoi(input);

            if (loan.loan_term <= 0) {
                printf("Invalid loan term. Please enter a positive number.\n");
                continue;
            }

            break;
        }

        calculate_monthly_payment(&loan, &monthly_payment);

        printf("Monthly payment: $%.2f\n", monthly_payment);
        total_payments += monthly_payment;
        total_interest += monthly_payment * loan.interest_rate;

        printf("Total payments: $%.2f\n", total_payments);
        printf("Total interest paid: $%.2f\n", total_interest);

        printf("Press Enter to calculate another mortgage or any other key to exit.\n");
        if (feof(stdin)) {
            break;
        }
    }

    return 0;
}