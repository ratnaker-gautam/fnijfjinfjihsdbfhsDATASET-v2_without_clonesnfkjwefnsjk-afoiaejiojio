//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int months) {
    return (principal * interest_rate * pow((1 + interest_rate), months)) / (pow((1 + interest_rate), months) - 1);
}

// Function to calculate total interest
double calculate_total_interest(double principal, double interest_rate, int months) {
    return (principal * interest_rate * months) - principal;
}

// Function to calculate total cost
double calculate_total_cost(double principal, double interest_rate, int months) {
    return principal + calculate_total_interest(principal, interest_rate, months);
}

// Function to calculate amortization schedule
void calculate_amortization_schedule(double principal, double interest_rate, int months) {
    printf("Amortization Schedule:\n");
    int i;
    for (i = 1; i <= months; i++) {
        double monthly_interest = principal * interest_rate / 12;
        double monthly_payment = calculate_monthly_payment(principal, interest_rate, months);
        double remaining_principal = principal - monthly_payment;
        printf("Month %d: Monthly Payment: $%.2f\n", i, monthly_payment);
        printf("              Interest: $%.2f\n", monthly_interest);
        printf("              Principal: $%.2f\n", monthly_payment - monthly_interest);
        printf("              Remaining Principal: $%.2f\n\n", remaining_principal);
        principal = remaining_principal;
    }
}

int main() {
    double principal, interest_rate, monthly_payment, total_interest, total_cost;
    int months;

    // Get user input for principal, interest rate, and number of months
    printf("Enter the principal amount: $");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &interest_rate);
    printf("Enter the number of months for the mortgage: ");
    scanf("%d", &months);

    // Calculate monthly payment
    monthly_payment = calculate_monthly_payment(principal, interest_rate, months);

    // Calculate total interest and total cost
    total_interest = calculate_total_interest(principal, interest_rate, months);
    total_cost = calculate_total_cost(principal, interest_rate, months);

    // Display results
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest: $%.2f\n", total_interest);
    printf("Total Cost: $%.2f\n", total_cost);

    // Generate amortization schedule
    calculate_amortization_schedule(principal, interest_rate, months);

    return 0;
}