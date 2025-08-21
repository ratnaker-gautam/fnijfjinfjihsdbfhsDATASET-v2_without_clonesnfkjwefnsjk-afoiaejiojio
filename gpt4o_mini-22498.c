//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: standalone
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;
    double denominator = pow(1 + monthlyInterestRate, numberOfPayments) - 1;

    if (denominator == 0) {
        return 0; // When interest rate is 0%
    }

    return (principal * monthlyInterestRate * pow(1 + monthlyInterestRate, numberOfPayments)) / denominator;
}

// Function to display the mortgage calculation results
void displayMortgageDetails(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    printf("\n***** Mortgage Details *****\n");
    printf("Loan Amount (Principal): $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Term of Loan: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment Over Life of Loan: $%.2f\n", monthlyPayment * years * 12);
    printf("Total Interest Paid: $%.2f\n", (monthlyPayment * years * 12) - principal);
    printf("*****************************\n");
}

// Main function to take user input and execute mortgage calculation
int main() {
    double principal;
    double annualInterestRate;
    int years;
    
    printf("Welcome to the Mortgage Calculator!\n");
    
    // Input loan amount
    printf("Enter the loan amount (Principal): $");
    scanf("%lf", &principal);
        
    // Input annual interest rate
    printf("Enter the annual interest rate (%%): ");
    scanf("%lf", &annualInterestRate);
    
    // Input loan term in years
    printf("Enter the term of the loan (in years): ");
    scanf("%d", &years);

    // Validate the input values
    if(principal <= 0 || annualInterestRate < 0 || years <= 0) {
        printf("Invalid input values. Please enter positive numbers.\n");
        return 1;
    }

    // Calculate and display mortgage details
    displayMortgageDetails(principal, annualInterestRate, years);
    
    // Prompt for another calculation
    char anotherCalculation;
    printf("Would you like to perform another calculation? (y/n): ");
    scanf(" %c", &anotherCalculation);
    
    while (anotherCalculation == 'y' || anotherCalculation == 'Y') {
        printf("Enter the loan amount (Principal): $");
        scanf("%lf", &principal);
        
        printf("Enter the annual interest rate (%%): ");
        scanf("%lf", &annualInterestRate);
        
        printf("Enter the term of the loan (in years): ");
        scanf("%d", &years);

        if(principal <= 0 || annualInterestRate < 0 || years <= 0) {
            printf("Invalid input values. Please enter positive numbers.\n");
            return 1;
        }

        displayMortgageDetails(principal, annualInterestRate, years);
        
        printf("Would you like to perform another calculation? (y/n): ");
        scanf(" %c", &anotherCalculation);
    }

    printf("Thank you for using the Mortgage Calculator. Goodbye!\n");
    return 0;
}