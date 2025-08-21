//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

double get_interest_rate() {
    double interest_rate;
    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);
    return interest_rate;
}

double get_loan_amount() {
    double loan_amount;
    printf("Enter the loan amount: ");
    scanf("%lf", &loan_amount);
    return loan_amount;
}

double get_term() {
    double term;
    printf("Enter the term of the loan in years: ");
    scanf("%lf", &term);
    return term;
}

double calculate_monthly_payment(double loan_amount, double interest_rate, double term) {
    double monthly_interest_rate = interest_rate / 12;
    double number_of_payments = term * 12;
    double monthly_payment = (loan_amount * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -number_of_payments));
    return monthly_payment;
}

double calculate_total_cost(double loan_amount, double interest_rate, double term) {
    double total_cost = loan_amount * (interest_rate / 12) * term * 12;
    return total_cost;
}

int main() {
    double interest_rate = get_interest_rate();
    double loan_amount = get_loan_amount();
    double term = get_term();

    double monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, term);
    double total_cost = calculate_total_cost(loan_amount, interest_rate, term);

    printf("Monthly payment: $%.2lf\n", monthly_payment);
    printf("Total cost: $%.2lf\n", total_cost);

    return 0;
}