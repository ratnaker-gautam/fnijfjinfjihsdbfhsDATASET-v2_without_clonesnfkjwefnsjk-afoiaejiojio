//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: calm
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    double monthlyPayment;

    // Using the formula to calculate monthly payment
    monthlyPayment = (principal * monthlyRate) / 
                     (1 - pow((1 + monthlyRate), -totalPayments));
    
    return monthlyPayment;
}

// Function to display the mortgage payment schedule
void displayAmortizationSchedule(double principal, double annualRate, int years, double monthlyPayment) {
    double balance = principal;
    double monthlyRate = annualRate / 100 / 12;
    double interestPayment, principalPayment;

    printf("\nAmortization Schedule:\n");
    printf("Payment\t\tPrincipal\tInterest\tBalance\n");

    for (int i = 1; i <= years * 12; i++) {
        interestPayment = balance * monthlyRate;
        principalPayment = monthlyPayment - interestPayment;
        balance -= principalPayment;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\n", i, principalPayment, interestPayment, balance > 0 ? balance : 0);
    }
}

// Main function to drive the program
int main() {
    double principal, annualRate;
    int years;
    
    // Prompting user to input mortgage details
    printf("Welcome to the Mortgage Calculator\n");

    printf("Enter the loan amount (Principal): $");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);

    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    // Validating the user input
    if (principal <= 0 || annualRate < 0 || years <= 0) {
        printf("Invalid input values. Please enter positive numbers.\n");
        return 1;
    }

    // Calculating monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    // Displaying the results
    printf("The monthly payment is: $%.2f\n", monthlyPayment);
    
    // Showing amortization schedule
    displayAmortizationSchedule(principal, annualRate, years, monthlyPayment);

    return 0;
}