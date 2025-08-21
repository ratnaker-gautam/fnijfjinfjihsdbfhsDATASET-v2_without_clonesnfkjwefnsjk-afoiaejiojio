//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: statistical
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

// Function to display the amortization schedule
void displayAmortizationSchedule(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double remainingBalance = principal;

    printf("\nAmortization Schedule:\n");
    printf("--------------------------------------------------\n");
    printf("|   Payment No.  |   Interest Paid   |   Principal Paid   |   Remaining Balance   |\n");
    printf("--------------------------------------------------\n");

    for (int paymentNumber = 1; paymentNumber <= numberOfPayments; paymentNumber++) {
        double interestPaid = remainingBalance * monthlyInterestRate;
        double principalPaid = monthlyPayment - interestPaid;
        remainingBalance -= principalPaid;

        printf("|      %3d       |       %.2f       |        %.2f        |        %.2f       |\n",
               paymentNumber, interestPaid, principalPaid, remainingBalance > 0 ? remainingBalance : 0.00);
    }

    printf("--------------------------------------------------\n");
}

// Statistical function to calculate overall interest paid over the life of the loan
double calculateTotalInterestPaid(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    return (monthlyPayment * numberOfPayments) - principal;
}

// Main function
int main() {
    double principal;
    double annualInterestRate;
    int years;

    // Input Section
    printf("Welcome to the Mortgage Calculator!\n");

    printf("Enter the principal amount (Loan Amount): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    int numberOfPayments = years * 12; // Convert years to months

    // Calculation
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    double totalInterestPaid = calculateTotalInterestPaid(principal, annualInterestRate, numberOfPayments);

    // Display results
    printf("\nMonthly Payment: %.2f\n", monthlyPayment);
    printf("Total Interest Paid over the life of the loan: %.2f\n", totalInterestPaid);
    
    // Display amortization schedule
    displayAmortizationSchedule(principal, annualInterestRate, numberOfPayments);

    return 0;
}