//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    double principal, rate, term;
    int payment_frequency;
    double payment, total_payment, interest_payment, principal_payment;
    char payment_type;

    // Ask user for input
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &rate);

    printf("Enter the term of the mortgage (in years): ");
    scanf("%d", &term);

    printf("Enter the payment frequency (monthly, bi-weekly or weekly): ");
    scanf(" %c", &payment_type);

    if (payment_type =='m') {
        payment_frequency = 12;
    } else if (payment_type == 'b') {
        payment_frequency = 26;
    } else if (payment_type == 'w') {
        payment_frequency = 52;
    } else {
        printf("Invalid payment frequency.\n");
        return 1;
    }

    // Calculate monthly payment
    payment = principal * rate / (1 - pow(1 + rate / (payment_frequency * 12), -payment_frequency * 12 * term));

    // Calculate total payment
    total_payment = payment * payment_frequency * term;

    // Calculate interest payment
    interest_payment = total_payment - principal;

    // Calculate principal payment
    principal_payment = payment - interest_payment;

    // Print results
    printf("Monthly payment: $%.2lf\n", payment);
    printf("Total payment: $%.2lf\n", total_payment);
    printf("Interest payment: $%.2lf\n", interest_payment);
    printf("Principal payment: $%.2lf\n", principal_payment);

    return 0;
}