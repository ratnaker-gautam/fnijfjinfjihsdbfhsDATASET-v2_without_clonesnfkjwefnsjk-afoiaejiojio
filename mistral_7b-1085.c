//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MONTHS_PER_YEAR 12
#define PRINT_DECIMALS 2

typedef struct {
    double principal;
    double annual_interest_rate;
    int loan_term_years;
} mortgage_params;

double calculate_mortgage(mortgage_params params) {
    double monthly_interest_rate = params.annual_interest_rate / MONTHS_PER_YEAR;
    double loan_term_months = params.loan_term_years * MONTHS_PER_YEAR;
    double monthly_payment = pow(1 + monthly_interest_rate, loan_term_months) * params.principal * monthly_interest_rate / (pow(1 + monthly_interest_rate, loan_term_months) - 1);
    return monthly_payment;
}

void print_mortgage(mortgage_params params, double monthly_payment) {
    double monthly_payment_formatted, total_payment_formatted;
    int total_payment_digits = 0;

    double total_payment = monthly_payment * MONTHS_PER_YEAR * params.loan_term_years;

    // Format monthly payment
    if (PRINT_DECIMALS > 0) {
        monthly_payment_formatted = monthly_payment;
        for (int i = 1; i <= PRINT_DECIMALS; i++) {
            monthly_payment *= 10;
            monthly_payment = floor(monthly_payment) + (monthly_payment - floor(monthly_payment)) * pow(10, i) / pow(10, i);
            monthly_payment /= 10;
        }
        printf("Monthly payment: $%.2f\n", monthly_payment);
    } else {
        monthly_payment_formatted = floor(monthly_payment);
        printf("Monthly payment: $%.0f\n", monthly_payment_formatted);
    }

    // Format total payment
    total_payment_formatted = total_payment;
    while (total_payment_formatted < 0) {
        total_payment_formatted *= -10;
        total_payment_formatted /= 10;
        total_payment_digits++;
    }
    printf("Total payment: $%.%df\n", PRINT_DECIMALS + total_payment_digits, total_payment_formatted);
}

int main() {
    mortgage_params params = {.principal = 250000.0, .annual_interest_rate = 3.5, .loan_term_years = 30};
    double monthly_payment = calculate_mortgage(params);
    print_mortgage(params, monthly_payment);

    return EXIT_SUCCESS;
}