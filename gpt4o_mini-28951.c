//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: relaxed
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12; // Convert annual rate to monthly and to decimal
    int totalPayments = years * 12; // Total number of monthly payments
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
    return monthlyPayment;
}

int main() {
    double principal; // Principal amount
    double annualRate; // Annual interest rate
    int years; // Number of years for the loan
    
    printf("Welcome to the Relaxed Mortgage Calculator!\n");
    printf("Let's help you figure out your monthly mortgage payment.\n\n");
    
    // Get user input for principal
    printf("Enter the principal amount (loan amount) in dollars: ");
    scanf("%lf", &principal);
    
    // Get user input for annual interest rate
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);
    
    // Get user input for number of years
    printf("Enter the duration of the loan in years: ");
    scanf("%d", &years);
    
    printf("\n\nCalculating your monthly payment...\n");
    
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    printf("\nFantastic! Here are your results:\n");
    printf("----------------------------------------\n");
    printf("Loan Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Duration of Loan: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("----------------------------------------\n");
    
    // Offer additional details
    printf("Note: This calculation does not include property taxes or insurance.\n");
    printf("It's a great idea to factor those into your budget!\n");
    printf("Thank you for using the Relaxed Mortgage Calculator!\n");
    
    return 0; // Exit the program successfully
}