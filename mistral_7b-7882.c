//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MONTHS_IN_YEAR 12
#define MIN_PAYMENT_TERM 1
#define MAX_PAYMENT_TERM 30

typedef struct mortgage_calculator {
    double principal;
    double annual_interest_rate;
    int payment_term;
} mortgage_calculator;

void calculate_monthly_payment(mortgage_calculator *calculator, double *monthly_payment) {
    *monthly_payment = calculator->principal * calculator->annual_interest_rate / (12 * pow(1 + calculator->annual_interest_rate / MONTHS_IN_YEAR, calculator->payment_term));
}

void print_results(mortgage_calculator calculator, double monthly_payment, int payment_number) {
    double total_interest_paid = 0;
    double total_principal_paid = 0;

    printf("Mortgage Calculator Results:\n");
    printf("-----------------------------\n");
    printf("Principal: $%.2f\n", calculator.principal);
    printf("Annual Interest Rate: %.2f%%\n", calculator.annual_interest_rate * 100);
    printf("Payment Term: %d months\n", calculator.payment_term);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Payments: %d\n", calculator.payment_term * MONTHS_IN_YEAR);

    for (int i = 1; i <= calculator.payment_term * MONTHS_IN_YEAR; i++) {
        double current_payment = monthly_payment;
        total_principal_paid += current_payment;
        total_interest_paid += current_payment * calculator.annual_interest_rate / MONTHS_IN_YEAR;

        if (i <= calculator.payment_term) {
            printf("Month %d: Principal: $%.2f, Interest: $%.2f, Payment: $%.2f\n", i, 0, current_payment * calculator.annual_interest_rate / MONTHS_IN_YEAR, current_payment);
        } else {
            printf("Month %d: Principal: $%.2f, Interest: $%.2f, Payment: $%.2f, Total Principal Paid: $%.2f, Total Interest Paid: $%.2f\n", i, total_principal_paid, 0, current_payment, total_principal_paid, total_interest_paid);
        }

        if (i == payment_number) {
            break;
        }
    }
}

int main() {
    mortgage_calculator calculator = {.principal = 250000, .annual_interest_rate = 0.0468, .payment_term = 15};
    double monthly_payment;

    calculate_monthly_payment(&calculator, &monthly_payment);
    print_results(calculator, monthly_payment, 180); // Display results for the first 15 years of payments

    return EXIT_SUCCESS;
}