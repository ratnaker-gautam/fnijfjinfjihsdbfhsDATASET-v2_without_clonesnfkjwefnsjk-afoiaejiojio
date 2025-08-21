//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: thoughtful
#include <stdio.h>
#include <math.h>

void display_intro();
double calculate_monthly_payment(double principal, double annual_rate, int years);
void display_amortization_schedule(double principal, double annual_rate, int years);

int main() {
    double principal, annual_rate;
    int years;

    display_intro();
    
    printf("Enter the principal amount (loan amount): ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &annual_rate);
    annual_rate /= 100; // Convert percentage to a decimal

    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    double monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    printf("\nYour monthly payment is: %.2f\n\n", monthly_payment);

    display_amortization_schedule(principal, annual_rate, years);

    return 0;
}

void display_intro() {
    printf("Welcome to the C Mortgage Calculator!\n");
    printf("This program will help you calculate the monthly payment for your mortgage.\n");
    printf("You will also receive an amortization schedule detailing each payment.\n");
    printf("Let's get started!\n");
}

double calculate_monthly_payment(double principal, double annual_rate, int years) {
    double monthly_rate = annual_rate / 12; // Monthly interest rate
    int months = years * 12; // Total number of payments

    double monthly_payment = (principal * monthly_rate) / 
                             (1 - pow(1 + monthly_rate, -months));
    return monthly_payment;
}

void display_amortization_schedule(double principal, double annual_rate, int years) {
    double monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    double monthly_rate = annual_rate / 12; // Monthly interest rate
    double remaining_balance = principal;

    printf("Amortization Schedule:\n");
    printf("%-10s %-15s %-15s %-15s %-15s\n", "Payment#", "Payment", "Interest", "Principal", "Balance");

    for (int i = 1; i <= years * 12; i++) {
        double interest_payment = remaining_balance * monthly_rate;
        double principal_payment = monthly_payment - interest_payment;
        remaining_balance -= principal_payment;

        printf("%-10d $%-14.2f $%-14.2f $%-14.2f $%-14.2f\n", 
               i, monthly_payment, interest_payment, principal_payment, remaining_balance);

        if (remaining_balance < 0) {
            remaining_balance = 0; // To avoid negative balances
        }
    }
}