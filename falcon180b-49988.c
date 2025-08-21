//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of decimal places to display
#define MAX_DECIMALS 2

// Define the mortgage payment function prototype
double mortgage_payment(double principal, double interest_rate, int term, int compounding_frequency);

// Define the amortization schedule function prototype
void amortization_schedule(double principal, double interest_rate, int term, int compounding_frequency);

// Define the main function
int main() {
    double principal;
    double interest_rate;
    int term;
    int compounding_frequency;

    printf("Enter the principal amount (in USD): ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (%): ");
    scanf("%lf", &interest_rate);

    printf("Enter the term (in years): ");
    scanf("%d", &term);

    printf("Enter the compounding frequency (monthly/yearly): ");
    scanf(" %s", &compounding_frequency);

    double monthly_interest_rate = interest_rate / 12.0;
    int num_payments = term * 12;
    double monthly_payment = mortgage_payment(principal, monthly_interest_rate, num_payments, compounding_frequency);

    printf("\nMonthly payment: $%.2f\n", monthly_payment);
    amortization_schedule(principal, monthly_interest_rate, num_payments, compounding_frequency);

    return 0;
}

// Define the mortgage payment function
double mortgage_payment(double principal, double interest_rate, int term, int compounding_frequency) {
    double payment = (principal * interest_rate) / (1 - pow(1 + interest_rate, -term * compounding_frequency));
    return payment;
}

// Define the amortization schedule function
void amortization_schedule(double principal, double interest_rate, int term, int compounding_frequency) {
    double monthly_interest_rate = interest_rate / 12.0;
    int num_payments = term * 12;
    double monthly_payment = mortgage_payment(principal, monthly_interest_rate, num_payments, compounding_frequency);

    printf("\nAmortization schedule:\n");
    printf("Payment #\tPrincipal\tInterest\tBalance\n");
    printf("---------------------------------------------\n");
    for (int i = 1; i <= num_payments; i++) {
        double balance = principal;
        double interest = balance * monthly_interest_rate;
        double principal_payment = monthly_payment - interest;
        balance -= principal_payment;
        printf("%d\t\t$%.2f\t\t$%.2f\t\t$%.2f\n", i, principal_payment, interest, balance);
    }
}