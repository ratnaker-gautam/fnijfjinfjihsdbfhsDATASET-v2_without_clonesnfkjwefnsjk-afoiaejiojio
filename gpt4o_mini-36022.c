//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: accurate
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;

    // Using the formula for monthly payment calculation
    double payment = principal * (monthlyRate * pow(1 + monthlyRate, numberOfPayments)) / 
                     (pow(1 + monthlyRate, numberOfPayments) - 1);

    return payment;
}

// Function to display amortization schedule
void displayAmortizationSchedule(double principal, double annualRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    double monthlyRate = annualRate / 100 / 12;
    double totalInterest = 0;

    printf("\nAmortization Schedule:\n");
    printf("-------------------------------------------------------------\n");
    printf("| Payment No | Payment | Principal | Interest | Remaining Balance |\n");
    printf("-------------------------------------------------------------\n");

    double remainingBalance = principal;

    for (int paymentNumber = 1; paymentNumber <= years * 12; paymentNumber++) {
        double interest = remainingBalance * monthlyRate;
        double principalPayment = monthlyPayment - interest;
        remainingBalance -= principalPayment;

        // Sum total interest paid
        totalInterest += interest;

        printf("| %-11d | %.2f | %.2f | %.2f | %.2f |\n", 
               paymentNumber, 
               monthlyPayment, 
               principalPayment, 
               interest, 
               remainingBalance > 0 ? remainingBalance : 0); // Check for negative balance
    }

    printf("-------------------------------------------------------------\n");
    printf("Total Interest Paid: %.2f\n", totalInterest);
    printf("Total Payment: %.2f\n", monthlyPayment * years * 12);
}

int main() {
    double principal = 0;
    double annualRate = 0;
    int years = 0;

    // User input for mortgage details
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount (Principal): ");
    scanf("%lf", &principal);
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);
    printf("Please enter the number of years for the mortgage: ");
    scanf("%d", &years);

    // Calculate the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    printf("\nBased on your inputs:\n");
    printf("Loan Amount: %.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Number of years: %d\n", years);
    printf("Monthly Payment: %.2f\n", monthlyPayment);

    // Display amortization schedule
    displayAmortizationSchedule(principal, annualRate, years);

    return 0;
}