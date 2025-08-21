//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    double denominator = pow(1 + monthlyRate, numberOfPayments) - 1;
    
    if (denominator == 0) return 0;

    return (principal * monthlyRate * pow(1 + monthlyRate, numberOfPayments)) / denominator;
}

int main() {
    double principal;
    double annualRate;
    int years;
    
    printf("Welcome to the Mortgage Calculator!\n");
    
    // Getting loan amount
    printf("Please enter the loan amount (principal): ");
    if (scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("Invalid input. Please enter a positive number for loan amount.\n");
        return 1;
    }
    clearInputBuffer();
    
    // Getting annual interest rate
    printf("Please enter the annual interest rate (as a percentage): ");
    if (scanf("%lf", &annualRate) != 1 || annualRate < 0) {
        printf("Invalid input. Please enter a non-negative number for interest rate.\n");
        return 1;
    }
    clearInputBuffer();
    
    // Getting loan term
    printf("Please enter the loan term (in years): ");
    if (scanf("%d", &years) != 1 || years <= 0) {
        printf("Invalid input. Please enter a positive integer for the loan term.\n");
        return 1;
    }
    clearInputBuffer();
    
    // Calculate the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    // Display the results
    printf("\n--- Mortgage Payment Summary ---\n");
    printf("Loan Amount (Principal): $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    
    printf("\nThank you for using the Mortgage Calculator!\n");

    return 0;
}