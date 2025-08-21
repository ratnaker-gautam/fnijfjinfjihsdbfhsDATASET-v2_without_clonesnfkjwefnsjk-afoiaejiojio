//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>

#define MONTHS_IN_YEAR 12

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / (MONTHS_IN_YEAR * 100);
    double payment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return payment;
}

// Function to calculate total payment
double calculateTotalPayment(double monthlyPayment, int numberOfPayments) {
    return monthlyPayment * numberOfPayments;
}

// Function to calculate total interest paid
double calculateTotalInterest(double totalPayment, double principal) {
    return totalPayment - principal;
}

// Function to display the results
void displayResults(double principal, double annualInterestRate, int years, double monthlyPayment, double totalPayment, double totalInterest) {
    printf("\nMortgage Calculation Results:\n");
    printf("------------------------------\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years (%d months)\n", years, years * MONTHS_IN_YEAR);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over the life of the loan: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    // Prompt user for input
    printf("Welcome to the Mortgage Calculator\n");
    printf("Please enter the Principal Amount: $");
    scanf("%lf", &principal);
    
    printf("Please enter the Annual Interest Rate (in percentage): ");
    scanf("%lf", &annualInterestRate);

    printf("Please enter the Loan Term (in years): ");
    scanf("%d", &years);

    // Calculate number of payments
    int numberOfPayments = years * MONTHS_IN_YEAR;

    // Calculate the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);

    // Calculate total payment and total interest
    double totalPayment = calculateTotalPayment(monthlyPayment, numberOfPayments);
    double totalInterest = calculateTotalInterest(totalPayment, principal);

    // Display the results
    displayResults(principal, annualInterestRate, years, monthlyPayment, totalPayment, totalInterest);

    return 0;
}