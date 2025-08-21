//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Define constants
#define MONTHS_PER_YEAR 12
#define YEARS_PER_DECADE 10

// Define functions
double mortgage_payment(double principal, double interest_rate, double years);
double total_cost(double principal, double interest_rate, double years);
double monthly_payment(double principal, double interest_rate, double years);
double down_payment(double principal, double interest_rate, double years);

// Main function
int main() {
    double principal, interest_rate, years, monthly_payment;

    // Get user input
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter the number of years: ");
    scanf("%lf", &years);

    // Calculate mortgage payment
    monthly_payment = mortgage_payment(principal, interest_rate, years);

    // Print results
    printf("Monthly mortgage payment: $%.2lf\n", monthly_payment);
    printf("Total cost of mortgage: $%.2lf\n", total_cost(principal, interest_rate, years));
    printf("Down payment: $%.2lf\n", down_payment(principal, interest_rate, years));

    return 0;
}

// Calculate mortgage payment
double mortgage_payment(double principal, double interest_rate, double years) {
    double monthly_interest_rate, monthly_payment;

    // Calculate monthly interest rate
    monthly_interest_rate = interest_rate / (MONTHS_PER_YEAR * YEARS_PER_DECADE);

    // Calculate mortgage payment
    monthly_payment = principal * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -YEARS_PER_DECADE * years));

    return monthly_payment;
}

// Calculate total cost of mortgage
double total_cost(double principal, double interest_rate, double years) {
    double monthly_payment, total_cost;

    // Calculate mortgage payment
    monthly_payment = mortgage_payment(principal, interest_rate, years);

    // Calculate total cost of mortgage
    total_cost = monthly_payment * MONTHS_PER_YEAR * years;

    return total_cost;
}

// Calculate down payment
double down_payment(double principal, double interest_rate, double years) {
    double down_payment;

    // Calculate down payment
    down_payment = principal * (1 - pow(1 + interest_rate / MONTHS_PER_YEAR, -MONTHS_PER_YEAR * years));

    return down_payment;
}