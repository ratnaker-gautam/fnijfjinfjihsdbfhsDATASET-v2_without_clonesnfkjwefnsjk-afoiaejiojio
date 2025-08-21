//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: accurate
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;

    double monthlyPayment = (principal * monthlyInterestRate) /
                            (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    
    return monthlyPayment;
}

// Function to calculate total payment and interest paid
void calculateTotalPaymentAndInterest(double principal, double monthlyPayment, int years) {
    int numberOfPayments = years * 12;
    double totalPayment = monthlyPayment * numberOfPayments;
    double totalInterest = totalPayment - principal;

    printf("Total Payment over %d years: $%.2f\n", years, totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

// Function to display mortgage table
void displayAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    printf("\nAmortization Schedule:\n");
    printf("-------------------------------------------------\n");
    printf("| Payment # | Principal | Interest | Remaining  |\n");
    printf("-------------------------------------------------\n");

    double remainingBalance = principal;
    for (int paymentNumber = 1; paymentNumber <= years * 12; paymentNumber++) {
        double interestForThisPayment = remainingBalance * monthlyInterestRate;
        double principalForThisPayment = monthlyPayment - interestForThisPayment;
        remainingBalance -= principalForThisPayment;

        printf("| %9d | $%8.2f | $%7.2f | $%10.2f |\n", paymentNumber, 
               principalForThisPayment, interestForThisPayment, remainingBalance);
    }
    printf("-------------------------------------------------\n");
}

// Main function
int main() {
    double principal;
    double annualInterestRate;
    int years;

    // User input
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount (principal): $");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);
    
    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    // Display results
    printf("\nMonthly Payment: $%.2f\n", monthlyPayment);
    calculateTotalPaymentAndInterest(principal, monthlyPayment, years);
    displayAmortizationSchedule(principal, annualInterestRate, years);

    return 0;
}