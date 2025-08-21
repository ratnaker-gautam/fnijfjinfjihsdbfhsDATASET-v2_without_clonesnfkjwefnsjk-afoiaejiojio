//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: curious
#include <stdio.h>
#include <math.h>

void display_intro() {
    printf("Welcome to the Curious Mortgage Calculator!\n");
    printf("Ah, yes! The journey of understanding your mortgage awaits you.\n");
    printf("Let us embark on this quest to unveil the secrets of your monthly payments.\n");
    printf("----------------------------------------------------\n");
}

double calculate_monthly_payment(double principal, double annual_rate, int years) {
    double monthly_rate = annual_rate / 12 / 100;
    int total_payments = years * 12;
    double denominator = pow(1 + monthly_rate, total_payments) - 1;

    if (denominator == 0) {
        return 0; // In case rates are zero, so no payments are needed.
    }

    return principal * monthly_rate * (pow(1 + monthly_rate, total_payments) / denominator);
}

void display_results(double principal, double annual_rate, int years, double monthly_payment) {
    printf("----------------------------------------------------\n");
    printf("Your mortgage details:\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annual_rate);
    printf("Loan Term: %d years\n", years);
    printf("Your calculated Monthly Payment is: $%.2f\n", monthly_payment);
    printf("----------------------------------------------------\n");
}

int main() {
    display_intro();

    double principal;
    double annual_rate;
    int years;

    printf("Enter the principal amount (loan amount): $");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annual_rate);
    
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    printf("Calculating your monthly payment...\n");
    
    double monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    
    display_results(principal, annual_rate, years, monthly_payment);
    
    printf("Thank you for using the Curious Mortgage Calculator!\n");
    printf("May your journey through the realm of finance remain enlightening and prosperous!\n");
    
    return 0;
}