//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>

void display_intro() {
    printf("========================================\n");
    printf("  Welcome to the Mortgage Calculator!  \n");
    printf("========================================\n\n");
    printf("This program will help you calculate the monthly payment\n");
    printf("for your mortgage based on the principal amount, rate,\n");
    printf("and the term of the loan.\n");
    printf("========================================\n\n");
}

void get_input(double* principal, double* annual_rate, int* years) {
    printf("Enter the principal amount (loan amount): $");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annual_rate);
    
    printf("Enter the number of years for the loan: ");
    scanf("%d", years);

    // Convert annual rate from percentage to decimal
    *annual_rate = *annual_rate / 100.0;
}

void calculate_monthly_payment(double principal, double annual_rate, int years, double* monthly_payment) {
    int months = years * 12; // Convert years to months
    double monthly_rate = annual_rate / 12.0;

    // Monthly payment formula
    *monthly_payment = (principal * monthly_rate) / 
                       (1 - pow(1 + monthly_rate, -months));
}

void display_results(double principal, double annual_rate, int years, double monthly_payment) {
    printf("\n========================================\n");
    printf(" Mortgage Details Summary\n");
    printf("========================================\n");
    printf(" Principal Amount:             $%.2f\n", principal);
    printf(" Annual Interest Rate:         %.2f%%\n", annual_rate * 100);
    printf(" Term of Loan:                 %d years\n", years);
    printf(" Monthly Payment:              $%.2f\n", monthly_payment);
    printf("========================================\n");
}

void execute_calculator() {
    double principal, annual_rate, monthly_payment;
    int years;

    display_intro();

    get_input(&principal, &annual_rate, &years);
    
    calculate_monthly_payment(principal, annual_rate, years, &monthly_payment);
    
    display_results(principal, annual_rate, years, monthly_payment);
}

int main() {
    execute_calculator();
    return 0;
}