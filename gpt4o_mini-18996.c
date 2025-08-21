//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 12.0 / 100.0;
    int numberOfPayments = years * 12;

    return (principal * monthlyInterestRate) / 
           (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

// Function to display the mortgage payment schedule
void displayPaymentSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double monthlyInterestRate = annualInterestRate / 12.0 / 100.0;
    double remainingBalance = principal;

    printf("\nMortgage Payment Schedule:\n");
    printf("----------------------------------------------------------\n");
    printf("Month | Principal Payment | Interest Payment | Remaining Balance\n");
    printf("----------------------------------------------------------\n");

    for (int month = 1; month <= years * 12; month++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        printf("%-6d | $%-17.2f | $%-15.2f | $%.2f\n",
               month, principalPayment, interestPayment, remainingBalance);
    }
    printf("----------------------------------------------------------\n");
    printf("Total Payment: $%.2f\n", monthlyPayment * years * 12);
}

int main() {
    printf("Welcome to the Mortgage Calculator!\n");
    
    double principal = 0.0;
    double annualInterestRate = 0.0;
    int years = 0;

    // Gather loan information from the user
    printf("Enter the loan amount (Principal): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    // Validate user inputs
    if (principal <= 0 || annualInterestRate <= 0 || years <= 0) {
        printf("Please enter valid positive values for principal, interest rate, and years.\n");
        return 1;
    }

    // Calculate and display the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    printf("\nYour monthly payment is: $%.2f\n", monthlyPayment);
    
    // Display the payment schedule
    displayPaymentSchedule(principal, annualInterestRate, years);

    printf("\nThank you for using the Mortgage Calculator!\n");
    return 0;
}