//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

/* Function to calculate monthly payment */
double calculate_monthly_payment(double principal, double interest, int term) {
    double monthly_rate = (interest / (12 * 100));
    double num_months = term * 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    return payment;
}

/* Function to calculate total interest */
double calculate_total_interest(double principal, double interest, int term) {
    double monthly_rate = (interest / (12 * 100));
    double num_months = term * 12;
    double total_interest = (principal * monthly_rate * num_months) - principal;
    return total_interest;
}

/* Function to calculate amortization schedule */
void calculate_amortization_schedule(double principal, double interest, int term) {
    double monthly_rate = (interest / (12 * 100));
    double num_months = term * 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    double balance = principal;
    int month = 1;

    printf("Amortization Schedule\n");
    printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");

    while (month <= num_months) {
        double interest_payment = balance * monthly_rate;
        double principal_payment = payment - interest_payment;
        balance -= principal_payment;

        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", month, payment, interest_payment, principal_payment, balance);

        month++;
    }
}

int main() {
    double principal, interest, term;

    /* Get input from user */
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (in percentage): ");
    scanf("%lf", &interest);

    printf("Enter the term of the mortgage (in years): ");
    scanf("%d", &term);

    /* Calculate monthly payment */
    double monthly_payment = calculate_monthly_payment(principal, interest, term);

    /* Calculate total interest */
    double total_interest = calculate_total_interest(principal, interest, term);

    /* Calculate amortization schedule */
    calculate_amortization_schedule(principal, interest, term);

    /* Print results */
    printf("\nMonthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest: $%.2f\n", total_interest);

    return 0;
}