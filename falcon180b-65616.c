//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, interest_rate, monthly_payment, monthly_interest_rate, outstanding_balance, paid_interest, paid_principal;
    int number_of_months, i;

    // Get input from user
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &interest_rate);
    printf("Enter the number of months: ");
    scanf("%d", &number_of_months);

    // Calculate monthly interest rate
    monthly_interest_rate = interest_rate / 1200;

    // Calculate monthly payment
    monthly_payment = principal * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -number_of_months));

    // Initialize variables for amortization schedule
    outstanding_balance = principal;
    paid_interest = 0;
    paid_principal = 0;

    // Print amortization schedule
    printf("\nAmortization Schedule\n");
    printf("Month\tPayment\tPrincipal\tInterest\tOutstanding Balance\n");
    for (i = 1; i <= number_of_months; i++) {
        paid_principal += monthly_payment - (monthly_payment * monthly_interest_rate);
        outstanding_balance -= paid_principal;
        paid_interest += monthly_payment - paid_principal;
        printf("%d\t%.2lf\t%.2lf\t%.2lf\t%.2lf\n", i, monthly_payment, paid_principal, monthly_payment - paid_principal, outstanding_balance);
    }

    // Print summary of mortgage
    printf("\n\nSummary of Mortgage:\n");
    printf("Principal: $%.2lf\n", principal);
    printf("Interest Rate: %.2lf%%\n", interest_rate * 100);
    printf("Number of Months: %d\n", number_of_months);
    printf("Monthly Payment: $%.2lf\n", monthly_payment);
    printf("Total Interest Paid: $%.2lf\n", paid_interest);
    printf("Total Principal Paid: $%.2lf\n", paid_principal);
    printf("Total Cost of Mortgage: $%.2lf\n", outstanding_balance + paid_interest);

    return 0;
}