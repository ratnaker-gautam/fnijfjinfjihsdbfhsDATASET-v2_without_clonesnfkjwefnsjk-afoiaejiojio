//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <math.h>

void display_intro() {
    printf("************************************************************\n");
    printf("*                 Sherlock Holmes Mortgage Calculator      *\n");
    printf("*                        By Dr. John Watson                *\n");
    printf("************************************************************\n");
    printf("In the spirit of curiosity, let us unravel the mystery of mortgage payments.\n");
}

double calculate_monthly_payment(double principal, double annual_rate, int years) {
    double monthly_rate = annual_rate / 100 / 12;
    int total_payments = years * 12;
    
    return principal * monthly_rate / (1 - pow(1 + monthly_rate, -total_payments));
}

void display_payment_schedule(double principal, double annual_rate, int years) {
    double monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    double monthly_rate = annual_rate / 100 / 12;
    double remaining_balance = principal;

    printf("\n************************************************************\n");
    printf("Payment Schedule:\n");
    printf("Month\tPayment\t\tPrincipal\tInterest\tRemaining Balance\n");
    printf("------------------------------------------------------------\n");

    for (int month = 1; month <= years * 12; month++) {
        double interest_payment = remaining_balance * monthly_rate;
        double principal_payment = monthly_payment - interest_payment;
        remaining_balance -= principal_payment;

        printf("%3d\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", month,
               monthly_payment, principal_payment, interest_payment, remaining_balance);
    }

    printf("************************************************************\n");
}

void display_calculator() {
    double principal;
    double annual_rate;
    int years;

    printf("Enter the principal amount (the loan value): ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &annual_rate);
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    double monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    printf("\nThe calculated monthly payment is: %.2f\n", monthly_payment);
    display_payment_schedule(principal, annual_rate, years);
}

int main() {
    display_intro();
    display_calculator();
    return 0;
}