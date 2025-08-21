//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: systematic
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int totalPayments) {
    double monthlyInterestRate = annualInterestRate / 12 / 100;
    double payment;

    if (annualInterestRate == 0) {
        payment = principal / totalPayments; // No interest case
    } else {
        payment = (principal * monthlyInterestRate) / 
                  (1 - pow(1 + monthlyInterestRate, -totalPayments));
    }

    return payment;
}

// Function to display amortization schedule
void displayAmortizationSchedule(double principal, double monthlyPayment, double annualInterestRate, int totalPayments) {
    double remainingBalance = principal;
    double monthlyInterestRate = annualInterestRate / 12 / 100;
    
    printf("\nAmortization Schedule:\n");
    printf("-------------------------------------------------\n");
    printf("Payment #\tPayment\t\tPrincipal\tInterest\tRemaining Balance\n");
    printf("-------------------------------------------------\n");

    for (int i = 1; i <= totalPayments; i++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", 
               i, monthlyPayment, principalPayment, interestPayment, remainingBalance);
    }
    
    printf("-------------------------------------------------\n");
}

int main() {
    double principal, annualInterestRate, monthlyPayment;
    int years;

    // Get user input
    printf("Welcome to the Mortgage Calculator!\n");
    
    printf("Enter the mortgage principal (loan amount): ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);

    printf("Enter the number of years for the mortgage: ");
    scanf("%d", &years);

    int totalPayments = years * 12; // Convert years to months

    // Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, totalPayments);
    
    // Display results
    printf("\nMonthly Payment: %.2f\n", monthlyPayment);
    
    // Display amortization schedule
    displayAmortizationSchedule(principal, monthlyPayment, annualInterestRate, totalPayments);

    return 0;
}