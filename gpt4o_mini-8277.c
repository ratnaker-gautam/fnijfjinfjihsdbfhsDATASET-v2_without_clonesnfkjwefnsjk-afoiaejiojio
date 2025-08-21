//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: recursive
#include <stdio.h>
#include <math.h>

#define EPSILON 0.01

// Function to calculate monthly payment recursively
double calculate_monthly_payment(double principal, double annual_rate, int years, double guess) {
    double monthly_rate = annual_rate / 100 / 12;
    int N = years * 12;
    
    // Calculate the monthly payment using the current guess
    double computed_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -N));
    
    // Calculate the difference from the desired principal
    double difference = computed_payment * (1 - pow(1 + monthly_rate, -N)) / monthly_rate - principal;

    // If the difference is within a small epsilon, we've found our payment
    if (fabs(difference) < EPSILON) {
        return computed_payment;
    }

    // If the computed difference is too high, we need a higher guess
    if (difference > 0) {
        return calculate_monthly_payment(principal, annual_rate, years, guess + 0.01);
    } else {  // If the computed difference is too low, we need a lower guess
        return calculate_monthly_payment(principal, annual_rate, years, guess - 0.01);
    }
}

// Main function to gather user input and initiate the calculation
int main() {
    double principal, annual_rate, monthly_payment;
    int years;

    // User prompts
    printf("Welcome to the Recursive Mortgage Calculator!\n");
    
    printf("Enter the principal amount (loan amount): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (percentage): ");
    scanf("%lf", &annual_rate);
    
    printf("Enter the term of the loan (in years): ");
    scanf("%d", &years);
    
    // Initial guess for the monthly payment
    double initial_guess = principal / (years * 12);
    
    // Calculate the monthly payment using recursion
    monthly_payment = calculate_monthly_payment(principal, annual_rate, years, initial_guess);
    
    // Display the result
    printf("Your monthly payment is: $%.2f\n", monthly_payment);
    
    return 0;
}