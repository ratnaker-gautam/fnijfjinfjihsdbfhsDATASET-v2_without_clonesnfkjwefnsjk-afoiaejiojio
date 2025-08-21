//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: retro
#include <stdio.h>
#include <math.h>

void display_header() {
    printf("==============================================\n");
    printf("       WELCOME TO THE RETRO MORTGAGE        \n");
    printf("                 CALCULATOR                 \n");
    printf("==============================================\n");
}

void display_instructions() {
    printf("To calculate your monthly mortgage payment,\n");
    printf("please enter the following information:\n");
    printf("  1. Principal amount (loan):\n");
    printf("  2. Annual interest rate (percentage):\n");
    printf("  3. Number of years for the loan:\n");
    printf("Press 'Enter' after each input.\n");
    printf("==============================================\n");
}

double calculate_monthly_payment(double principal, double annual_rate, int years) {
    double monthly_rate = annual_rate / 100 / 12; // Convert annual rate to monthly and from percentage
    int total_payments = years * 12; // Total number of payments
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -total_payments));
    return monthly_payment;
}

void get_user_input(double *principal, double *annual_rate, int *years) {
    printf("Enter the principal amount (loan): $");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (percentage): ");
    scanf("%lf", annual_rate);
    printf("Enter the number of years for the loan: ");
    scanf("%d", years);
}

void display_result(double principal, double annual_rate, int years, double monthly_payment) {
    printf("==============================================\n");
    printf("Your mortgage details:\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annual_rate);
    printf("Loan Term: %d years\n", years);
    printf("----------------------------------------------\n");
    printf("Your monthly payment will be: $%.2f\n", monthly_payment);
    printf("==============================================\n");
}

int main() {
    double principal, annual_rate, monthly_payment;
    int years;

    display_header();
    display_instructions();
    get_user_input(&principal, &annual_rate, &years);
    
    monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    display_result(principal, annual_rate, years, monthly_payment);

    printf("Thank you for using the Retro Mortgage Calculator!\n");
    printf("==============================================\n");
    return 0;
}