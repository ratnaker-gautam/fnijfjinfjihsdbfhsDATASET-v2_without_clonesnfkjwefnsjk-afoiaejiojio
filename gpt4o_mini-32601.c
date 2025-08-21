//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: shape shifting
#include <stdio.h>
#include <math.h>

// Function declarations
void calculateMortgage(float principal, float annualInterestRate, int years);
void displayResults(float monthlyPayment, float totalPayment, float totalInterest);

// Main function - the entry point of the program
int main() {
    float principal; // The total amount of the loan
    float annualInterestRate; // The annual interest rate (as a percentage)
    int years; // The number of years for the loan

    // Start of user input
    printf("Welcome to the Mortgage Calculator! 🏠\n");
    printf("Let's help you plan your future!\n");

    printf("Enter the principal amount (loan amount): ");
    scanf("%f", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%f", &annualInterestRate);
    
    printf("Enter the loan term (in years): ");
    scanf("%d", &years);
    
    // Call the function to perform calculations
    calculateMortgage(principal, annualInterestRate, years);

    return 0; // End of the main function
}

// Function to calculate the monthly payment and total details
void calculateMortgage(float principal, float annualInterestRate, int years) {
    float monthlyInterestRate = annualInterestRate / 100 / 12; // Convert annual rate to monthly
    int numberOfPayments = years * 12; // Total number of monthly payments

    // Monthly payment calculations using the formula
    float monthlyPayment = (principal * monthlyInterestRate) /
                           (1 - pow(1 + monthlyInterestRate, -numberOfPayments));

    // Calculate total payment and total interest
    float totalPayment = monthlyPayment * numberOfPayments;
    float totalInterest = totalPayment - principal;

    // Call the function to display results
    displayResults(monthlyPayment, totalPayment, totalInterest);
}

// Function to display the mortgage results to the user
void displayResults(float monthlyPayment, float totalPayment, float totalInterest) {
    // Dynamic shapes of results !
    printf("\n🌟 Your Mortgage Details 🌟\n");
    printf("--------------------------------------------------\n");
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment Over the Life of the Loan: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("--------------------------------------------------\n");
    printf("Thank you for using the Mortgage Calculator! Have a great day! ☀️\n");
}