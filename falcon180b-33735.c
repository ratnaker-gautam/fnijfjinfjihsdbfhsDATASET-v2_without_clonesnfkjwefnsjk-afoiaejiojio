//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: modular
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int term) {
    double monthlyInterestRate = interestRate / 1200;
    double denominator = pow(1 + monthlyInterestRate, term) - 1;
    double monthlyPayment = principal * monthlyInterestRate * denominator;
    return monthlyPayment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double principal, double interestRate, int term) {
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, term);
    double totalInterest = (monthlyPayment * term) - principal;
    return totalInterest;
}

// Function to calculate amortization schedule
void calculateAmortizationSchedule(double principal, double interestRate, int term) {
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, term);
    double totalInterest = calculateTotalInterest(principal, interestRate, term);
    printf("Amortization Schedule:\n");
    printf("Term: %d\n", term);
    printf("Principal: $%.2f\n", principal);
    printf("Interest Rate: %.2f%%\n", interestRate * 100);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

// Main function
int main() {
    double principal, interestRate;
    int term;

    // Get user inputs
    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &interestRate);

    printf("Enter term in years: ");
    scanf("%d", &term);

    // Calculate monthly payment and total interest
    calculateAmortizationSchedule(principal, interestRate, term);

    return 0;
}