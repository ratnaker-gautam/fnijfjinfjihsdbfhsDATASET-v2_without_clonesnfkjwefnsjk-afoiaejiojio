//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>

// Function prototypes
double calculate_monthly_payment(double principal, double annual_interest_rate, int num_payments);

// Main function
int main() {
    // Initial declarations
    double principal = 0.0;
    double annual_interest_rate = 0.0;
    int num_payments = 0;
    double monthly_payment = 0.0;

    // Introduction to the program
    printf("Welcome to the Mortgage Calculator!\n");
    printf("You will be prompted to enter the necessary values.\n");

    // Input principal amount
    printf("Please enter the principal amount of the loan (in USD): ");
    scanf("%lf", &principal);

    // Input annual interest rate
    printf("Please enter the annual interest rate (as a percentage): ");
    scanf("%lf", &annual_interest_rate);

    // Input duration in years
    printf("Please enter the duration of the loan (in years): ");
    scanf("%d", &num_payments);

    // Convert annual interest rate to a decimal
    annual_interest_rate /= 100.0;

    // Convert duration in years to the number of monthly payments
    num_payments *= 12;

    // Calculate the monthly payment
    monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, num_payments);

    // Display results
    printf("Your monthly mortgage payment is: $%.2f\n", monthly_payment);

    // Conclusion
    printf("Thank you for using the Mortgage Calculator. Have a great day!\n");

    return 0;
}

// Function to calculate the monthly mortgage payment
double calculate_monthly_payment(double principal, double annual_interest_rate, int num_payments) {
    double monthly_interest_rate = annual_interest_rate / 12.0;

    if (monthly_interest_rate == 0) {
        // Handle cases where interest rate is 0
        return principal / num_payments;
    }

    // Calculate the monthly payment using the formula
    double monthly_payment = (principal * monthly_interest_rate) /
                             (1 - pow((1 + monthly_interest_rate), -num_payments));

    return monthly_payment;
}