//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: ephemeral
#include <stdio.h>
#include <math.h>

// Function to calculate the monthly mortgage payment
double calculate_mortgage(double principal, double annual_rate, int years) {
    double monthly_rate = annual_rate / 100 / 12;
    int months = years * 12;
    return (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -months));
}

// Function to gather user input
void gather_input(double *principal, double *annual_rate, int *years) {
    printf("Enter the principal amount (loan amount): ");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annual_rate);
    printf("Enter the number of years for the loan: ");
    scanf("%d", years);
}

// Function to display payment schedule
void display_payment_schedule(double principal, double annual_rate, int years) {
    double monthly_payment = calculate_mortgage(principal, annual_rate, years);
    double balance = principal;
    double interest, principal_payment;
    
    printf("\nPayment Schedule:\n");
    printf("------------------------------\n");
    printf("Payment\t\tPrincipal\tInterest\tBalance\n");
    printf("------------------------------\n");
    
    for (int month = 1; month <= years * 12; month++) {
        interest = balance * (annual_rate / 100 / 12);
        principal_payment = monthly_payment - interest;
        balance -= principal_payment;

        printf("%2d\t\t%.2f\t\t%.2f\t\t%.2f\n", month, principal_payment, interest, balance);
    }
    printf("------------------------------\n");
    printf("Total Payments: %.2f\n", monthly_payment * years * 12);
    printf("Total Interest Paid: %.2f\n", (monthly_payment * years * 12) - principal);
}

int main() {
    double principal, annual_rate;
    int years;

    printf("Welcome to the C Mortgage Calculator!\n");
    gather_input(&principal, &annual_rate, &years);
    
    double monthly_payment = calculate_mortgage(principal, annual_rate, years);
    
    printf("\nMonthly Payment: %.2f\n", monthly_payment);
    printf("Total Payment Over %d Years: %.2f\n", years, monthly_payment * years * 12);
    printf("Total Interest Paid: %.2f\n", (monthly_payment * years * 12) - principal);
    
    // Display detailed payment schedule
    display_payment_schedule(principal, annual_rate, years);
    
    return 0;
}