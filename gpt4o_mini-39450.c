//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: protected
#include <stdio.h>
#include <math.h>

// Function prototypes
void displayWelcomeMessage();
void getUserInput(double *principal, double *annualRate, int *years);
double calculateMonthlyPayment(double principal, double annualRate, int years);
void displayResult(double monthlyPayment);

int main() {
    // Variables declaration
    double principal, annualRate, monthlyPayment;
    int years;

    // Display welcome message
    displayWelcomeMessage();

    // Get the user input
    getUserInput(&principal, &annualRate, &years);

    // Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);

    // Display the result
    displayResult(monthlyPayment);

    return 0;
}

// Function to display a welcome message
void displayWelcomeMessage() {
    printf("=========================================\n");
    printf("      Welcome to the Mortgage Calculator!\n");
    printf("=========================================\n");
    printf("Calculate your monthly mortgage payments easily.\n");
    printf("=========================================\n");
}

// Function to get user input
void getUserInput(double *principal, double *annualRate, int *years) {
    printf("Enter the principal amount (loan): $");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", annualRate);
    
    printf("Enter the number of years for the loan: ");
    scanf("%d", years);
}

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = (annualRate / 100) / 12;
    int numberOfPayments = years * 12;

    if (annualRate == 0) {
        return principal / numberOfPayments;
    }

    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
}

// Function to display the result
void displayResult(double monthlyPayment) {
    printf("=========================================\n");
    printf("Your monthly payment is: $%.2f\n", monthlyPayment);
    printf("=========================================\n");
}