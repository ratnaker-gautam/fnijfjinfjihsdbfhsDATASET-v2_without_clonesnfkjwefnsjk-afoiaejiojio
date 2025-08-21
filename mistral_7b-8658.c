//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MONTHS_PER_YEAR 12

// Struct to represent Mortgage
typedef struct {
    double principal;
    double annual_rate;
    int term_years;
    int payment_frequency;
} Mortgage;

// Function to calculate mortgage payment
double mortgage_payment(Mortgage mortgage) {
    double monthly_rate = mortgage.annual_rate / (MONTHS_PER_YEAR * 100.0);
    double num_payments;

    if (mortgage.payment_frequency == 1) {
        num_payments = pow(1 + monthly_rate, mortgage.term_years * MONTHS_PER_YEAR);
    } else {
        num_payments = pow(1 + monthly_rate, mortgage.term_years * MONTHS_PER_YEAR / 2.0);
        num_payments *= 2;
    }

    double monthly_payment = mortgage.principal * monthly_rate * num_payments / (num_payments - pow(1 + monthly_rate, mortgage.term_years * MONTHS_PER_YEAR));
    return monthly_payment;
}

// Function to validate input
int validate_input(Mortgage * mortgage) {
    if (mortgage->principal <= 0 || mortgage->annual_rate <= 0 || mortgage->term_years <= 0 || mortgage->payment_frequency < 1 || mortgage->payment_frequency > 2) {
        printf("Invalid Input\n");
        return 1;
    }
    return 0;
}

int main() {
    Mortgage mortgage;
    printf("Enter Principal: ");
    scanf("%lf", &mortgage.principal);
    printf("Enter Annual Interest Rate: ");
    scanf("%lf", &mortgage.annual_rate);
    printf("Enter Loan Term in Years: ");
    scanf("%d", &mortgage.term_years);
    printf("Enter Payment Frequency (1 for Monthly, 2 for Biweekly): ");
    scanf("%d", &mortgage.payment_frequency);

    if (validate_input(&mortgage)) {
        return 1;
    }

    double monthly_payment = mortgage_payment(mortgage);
    printf("Monthly Payment: $%.2f\n", monthly_payment);

    return 0;
}