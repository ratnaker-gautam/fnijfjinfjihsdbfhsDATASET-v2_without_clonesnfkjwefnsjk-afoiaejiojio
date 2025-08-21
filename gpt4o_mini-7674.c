//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: automated
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double loanAmount, double annualInterestRate, int loanTermYears) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = loanTermYears * 12;

    // Using the formula for monthly mortgage payment calculation
    double monthlyPayment = (loanAmount * monthlyInterestRate) / 
                            (1 - pow(1 + monthlyInterestRate, -totalPayments));
    return monthlyPayment;
}

// Function to display amortization schedule
void displayAmortizationSchedule(double loanAmount, double annualInterestRate, int loanTermYears) {
    double monthlyPayment = calculateMonthlyPayment(loanAmount, annualInterestRate, loanTermYears);
    double remainingBalance = loanAmount;
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = loanTermYears * 12;

    printf("\nAmortization Schedule:\n");
    printf("Payment Number\tPrincipal Paid\tInterest Paid\tRemaining Balance\n");

    for (int paymentNumber = 1; paymentNumber <= totalPayments; paymentNumber++) {
        double interestPaid = remainingBalance * monthlyInterestRate;
        double principalPaid = monthlyPayment - interestPaid;
        remainingBalance -= principalPaid;

        printf("%-16d%-16.2f%-14.2f%-16.2f\n", paymentNumber, principalPaid, interestPaid, remainingBalance);
    }
}

// Main function
int main() {
    double loanAmount;
    double annualInterestRate;
    int loanTermYears;

    printf("Welcome to the Mortgage Calculator!\n");

    // Input loan amount
    printf("Enter the loan amount (e.g., 200000): ");
    scanf("%lf", &loanAmount);

    // Input annual interest rate
    printf("Enter the annual interest rate (e.g., 5 for 5%%): ");
    scanf("%lf", &annualInterestRate);

    // Input loan term in years
    printf("Enter the loan term in years (e.g., 30): ");
    scanf("%d", &loanTermYears);

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(loanAmount, annualInterestRate, loanTermYears);
    printf("\nYour monthly payment will be: %.2f\n", monthlyPayment);

    // Display the amortization schedule
    displayAmortizationSchedule(loanAmount, annualInterestRate, loanTermYears);

    return 0;
}