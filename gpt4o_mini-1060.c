//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: energetic
#include <stdio.h>
#include <math.h>

void display_intro() {
    printf("====================================\n");
    printf("         Mortgage Calculator        \n");
    printf("====================================\n");
    printf("Welcome! Let's calculate your mortgage!\n");
}

void get_mortgage_details(double *principal, double *annual_rate, int *years) {
    printf("Enter the loan principal (amount borrowed): ");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", annual_rate);
    
    printf("Enter the number of years to pay: ");
    scanf("%d", years);
}

double calculate_monthly_payment(double principal, double annual_rate, int years) {
    // Converting annual interest rate to monthly and decimal
    double monthly_rate = (annual_rate / 100.0) / 12.0;
    int total_payments = years * 12;

    // Using the formula for monthly payment calculation
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -total_payments));
    
    return monthly_payment;
}

void display_results(double principal, double annual_rate, int years, double monthly_payment) {
    printf("====================================\n");
    printf("Mortgage Details:\n");
    printf("Loan Principal: $%.2lf\n", principal);
    printf("Annual Interest Rate: %.2lf%%\n", annual_rate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2lf\n", monthly_payment);
    printf("====================================\n");
}

int main() {
    double principal, annual_rate, monthly_payment;
    int years;

    display_intro();
    get_mortgage_details(&principal, &annual_rate, &years);
    
    monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    
    display_results(principal, annual_rate, years, monthly_payment);
    
    return 0;
}