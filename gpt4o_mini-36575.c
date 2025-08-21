//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: intelligent
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMortgage(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;
    double numerator = monthlyInterestRate * pow(1 + monthlyInterestRate, totalPayments);
    double denominator = pow(1 + monthlyInterestRate, totalPayments) - 1;
    double monthlyPayment = principal * (numerator / denominator);
    return monthlyPayment;
}

// Function to display the payment breakdown over the years
void displayAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMortgage(principal, annualInterestRate, years);
    double remainingBalance = principal;
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;

    printf("\nAmortization Schedule:\n");
    printf("Payment Number\tPayment\t\tPrincipal\tInterest\tRemaining Balance\n");
    printf("--------------------------------------------------------------------------------\n");

    for (int paymentNumber = 1; paymentNumber <= totalPayments; paymentNumber++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        printf("%-15d $%-15.2f $%-15.2f $%-15.2f $%-15.2f\n",
               paymentNumber, monthlyPayment, principalPayment, interestPayment, remainingBalance);
    }
}

// Main function to drive the mortgage calculator
int main() {
    double principal, annualInterestRate;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount (principal): ");
    scanf("%lf", &principal);
    
    printf("Please enter the annual interest rate (percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Please enter the term of the loan (in years): ");
    scanf("%d", &years);

    // Calculate monthly payment
    double monthlyPayment = calculateMortgage(principal, annualInterestRate, years);
    
    printf("\nFor a loan amount of $%.2f at an annual interest rate of %.2f%% for %d years:\n", principal, annualInterestRate, years);
    printf("Your monthly payment will be: $%.2f\n", monthlyPayment);
    
    // Display the amortization schedule
    displayAmortizationSchedule(principal, annualInterestRate, years);
    
    return 0;
}