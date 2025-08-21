//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: artistic
#include <stdio.h>
#include <math.h>

void display_house() {
    printf("\n");
    printf("           /\\   \n");
    printf("          /  \\  \n");
    printf("         /    \\ \n");
    printf("        /______\\\n");
    printf("       |  ____  |\n");
    printf("       | |    | |\n");
    printf("       | |____| |\n");
    printf("       |________|\n");
    printf("\nWelcome to the Magical Mortgage Calculator!\n");
}

double calculate_monthly_payment(double principal, double annual_rate, int number_of_payments) {
    double monthly_rate = annual_rate / 100.0 / 12.0;
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -number_of_payments));
    return monthly_payment;
}

void get_input(double *principal, double *annual_rate, int *number_of_payments) {
    printf("Enter the principal amount (loan amount): $");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (in %%): ");
    scanf("%lf", annual_rate);
    printf("Enter the number of payments (in months): ");
    scanf("%d", number_of_payments);
}

void print_result(double principal, double annual_rate, int number_of_payments, double monthly_payment) {
    printf("\n\nCalculating your mortgage...\n\n");
    printf("Principal: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annual_rate);
    printf("Number of Payments: %d months\n", number_of_payments);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
}

int main() {
    double principal = 0.0;
    double annual_rate = 0.0;
    int number_of_payments = 0;

    display_house();
    
    get_input(&principal, &annual_rate, &number_of_payments);
    
    double monthly_payment = calculate_monthly_payment(principal, annual_rate, number_of_payments);
    
    print_result(principal, annual_rate, number_of_payments, monthly_payment);
    
    return 0;
}