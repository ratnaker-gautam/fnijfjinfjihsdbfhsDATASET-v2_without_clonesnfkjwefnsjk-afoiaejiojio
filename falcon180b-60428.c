//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: authentic
#include <stdio.h>
#include <math.h>

#define PI 3.14159

int main() {
    float principal, rate, term;
    int payment_freq;
    char payment_type;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the following information:\n");

    // Get user input for principal, rate, term, and payment frequency
    printf("Principal: $");
    scanf("%f", &principal);
    printf("Interest rate: ");
    scanf("%f", &rate);
    printf("Term (in years): ");
    scanf("%f", &term);
    printf("Payment frequency (monthly, quarterly, semi-annual, annual): ");
    scanf(" %c", &payment_type);
    printf("Enter payment frequency (1-12): ");
    scanf("%d", &payment_freq);

    // Calculate monthly payment
    float monthly_rate = rate / 12;
    float monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -term * 12));

    // Calculate total payment
    float total_payment = monthly_payment * term * 12;

    // Calculate total interest
    float total_interest = total_payment - principal;

    // Calculate amortization schedule
    float balance = principal;
    printf("\nAmortization Schedule:\n");
    for (int i = 1; i <= term * 12; i++) {
        float interest = balance * monthly_rate;
        float principal_payment = monthly_payment - interest;
        balance -= principal_payment;
        printf("%d\t%f\t%f\t%f\n", i, balance, interest, principal_payment);
    }

    // Print summary
    printf("\n\nSummary:\n");
    printf("Principal: $%.2f\n", principal);
    printf("Interest rate: %.2f%%\n", rate * 100);
    printf("Term: %d years\n", term);
    printf("Payment frequency: %c\n", payment_type);
    printf("Monthly payment: $%.2f\n", monthly_payment);
    printf("Total payment: $%.2f\n", total_payment);
    printf("Total interest: $%.2f\n", total_interest);

    return 0;
}