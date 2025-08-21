//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: shocked
#include <stdio.h>
#include <math.h>

// Function to display a shocking surprise
void displaySurprise(double monthlyPayment) {
    printf("\nWhoa! Did you just see that? Your monthly payment is: $%.2f!\n", monthlyPayment);
    printf("Isn't that a jaw-dropping figure? Hold onto your seats!\n");
}

// Function to calculate monthly mortgage payment
double calculateMortgagePayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12; // Convert annual to monthly and percentage to decimal
    int numberOfPayments = years * 12; // Total number of monthly payments

    // Formula for monthly payment calculation
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    
    return monthlyPayment; // Return the calculated monthly payment
}

int main() {
    double principal;             // The total amount of the mortgage
    double annualInterestRate;    // The annual interest rate
    int years;                   // The term of the loan in years

    // Shocking introduction
    printf("🔥 Welcome to the Mortgage Calculator! 🔥\n");
    printf("Get ready to unveil the shocking truth about your mortgage payments!\n");
    
    // Taking user input
    printf("Enter the loan principal amount (in dollars): ");
    scanf("%lf", &principal);
    
    printf("Shockingly reveal the annual interest rate (as a percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("How many years will you be in debt? (Enter number of years): ");
    scanf("%d", &years);
    
    // Ensure all inputs are positive
    if (principal < 0 || annualInterestRate < 0 || years < 0) {
        printf("Oops! Negative values aren't allowed! Please input positive numbers!\n");
        return 1;
    }

    // Calculate the monthly payment
    double monthlyPayment = calculateMortgagePayment(principal, annualInterestRate, years);
    
    // Display shocking results
    printf("\nCalculating your shocking monthly mortgage payment...\n");
    
    // Displays the shocking result
    displaySurprise(monthlyPayment);

    // Additionally display total payment and total interest
    double totalPayments = monthlyPayment * years * 12;
    double totalInterest = totalPayments - principal;

    printf("Total payment over the life of the loan: $%.2f\n", totalPayments);
    printf("Total interest paid over the life of the loan: $%.2f\n", totalInterest);
    
    // Final dramatic effect
    printf("Wow! That's a total of $%.2f that you'll have to manage.\n", totalPayments);
    printf("Stay strong, and make every dollar count!\n");

    return 0; // Exit successful
}