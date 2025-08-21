//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculate_monthly_payment(double amount, double interest_rate, int months)
{
    return (amount * interest_rate) / (1 - pow(1 + interest_rate, -months));
}

// Function to calculate total interest paid
double calculate_total_interest(double amount, double interest_rate, int months)
{
    return amount * interest_rate * months;
}

// Function to calculate total cost
double calculate_total_cost(double amount, double interest_rate, int months)
{
    return amount + calculate_total_interest(amount, interest_rate, months);
}

// Function to display results
void display_results(double amount, double interest_rate, int months)
{
    printf("Monthly payment: $%.2f\n", calculate_monthly_payment(amount, interest_rate, months));
    printf("Total interest paid: $%.2f\n", calculate_total_interest(amount, interest_rate, months));
    printf("Total cost: $%.2f\n", calculate_total_cost(amount, interest_rate, months));
}

int main()
{
    double amount, interest_rate, monthly_payment, total_interest, total_cost;
    int months;

    printf("Enter loan amount: ");
    scanf("%lf", &amount);

    printf("Enter interest rate (in percentage): ");
    scanf("%lf", &interest_rate);

    printf("Enter number of months: ");
    scanf("%d", &months);

    monthly_payment = calculate_monthly_payment(amount, interest_rate, months);
    total_interest = calculate_total_interest(amount, interest_rate, months);
    total_cost = calculate_total_cost(amount, interest_rate, months);

    display_results(amount, interest_rate, months);

    return 0;
}