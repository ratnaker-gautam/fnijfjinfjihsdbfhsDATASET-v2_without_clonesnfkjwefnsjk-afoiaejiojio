//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void calculateMortgage(double principal, double annualRate, int years);
void displayAmortizationSchedule(double principal, double annualRate, int years, double monthlyPayment);

int main() {
    double principal, annualRate;
    int years;
    
    printf("Welcome to the Intelligent Mortgage Calculator!\n");
    printf("Please enter the principal amount (loan amount): ");
    while (scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("Invalid input. Please enter a positive number for the principal: ");
        while(getchar() != '\n'); // Clear input buffer
    }

    printf("Please enter the annual interest rate (in percentage): ");
    while (scanf("%lf", &annualRate) != 1 || annualRate < 0) {
        printf("Invalid input. Please enter a non-negative number for the interest rate: ");
        while(getchar() != '\n'); // Clear input buffer
    }

    printf("Please enter the term of the loan (in years): ");
    while (scanf("%d", &years) != 1 || years <= 0) {
        printf("Invalid input. Please enter a positive integer for the term (in years): ");
        while(getchar() != '\n'); // Clear input buffer
    }

    calculateMortgage(principal, annualRate, years);
    return 0;
}

void calculateMortgage(double principal, double annualRate, int years) {
    double monthlyRate = (annualRate / 100) / 12;
    int totalPayments = years * 12;

    // Calculate monthly payment using the formula
    double monthlyPayment = principal * (monthlyRate * pow(1 + monthlyRate, totalPayments)) / (pow(1 + monthlyRate, totalPayments) - 1);

    printf("\nYour monthly payment is: %.2f\n", monthlyPayment);
    displayAmortizationSchedule(principal, annualRate, years, monthlyPayment);
}

void displayAmortizationSchedule(double principal, double annualRate, int years, double monthlyPayment) {
    printf("\nAmortization Schedule:\n");
    printf("%-10s%-15s%-15s%-15s%-15s\n", "Payment#", "Principal", "Interest", "Total Payment", "Balance");
    
    double balance = principal;
    double monthlyRate = (annualRate / 100) / 12;
    double totalPaid = 0;

    for (int i = 1; i <= years * 12; i++) {
        double interest = balance * monthlyRate;
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;
        totalPaid += monthlyPayment;

        // Avoid negative balance display
        if (balance < 0) balance = 0;

        // Display the payment details
        printf("%-10d%-15.2f%-15.2f%-15.2f%-15.2f\n", i, principalPayment, interest, monthlyPayment, balance);
    }

    printf("\nTotal amount paid over the term: %.2f\n", totalPaid);
    printf("Total interest paid: %.2f\n", totalPaid - principal);
}