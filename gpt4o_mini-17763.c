//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: single-threaded
#include <stdio.h>
#include <math.h>

void clearInputBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

void displayPaymentSchedule(double principal, double monthlyPayment, double annualInterestRate, int numberOfPayments) {
    double remainingBalance = principal;
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double totalInterest = 0;

    printf("\nPayment Schedule:\n");
    printf("--------------------------------------------------\n");
    printf("| Month | Principal Payment | Interest Payment | Remaining Balance |\n");
    printf("--------------------------------------------------\n");

    for (int month = 1; month <= numberOfPayments; month++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;
        totalInterest += interestPayment;

        printf("| %-6d | $%-17.2f | $%-15.2f | $%-17.2f |\n", 
                month, principalPayment, interestPayment, remainingBalance < 0 ? 0 : remainingBalance);
    }

    printf("--------------------------------------------------\n");
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    printf("Welcome to the C Mortgage Calculator!\n");
    printf("Please enter the principal loan amount ($): ");
    while (scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("Invalid input. Please enter a positive number for the principal: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    printf("Please enter the annual interest rate (%%): ");
    while (scanf("%lf", &annualInterestRate) != 1 || annualInterestRate < 0) {
        printf("Invalid input. Please enter a non-negative number for the interest rate: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    
    printf("Please enter the loan term in years: ");
    while (scanf("%d", &years) != 1 || years <= 0) {
        printf("Invalid input. Please enter a positive number for the loan term: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    int numberOfPayments = years * 12;
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);

    printf("\nLoan Details:\n");
    printf("Principal: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);

    displayPaymentSchedule(principal, monthlyPayment, annualInterestRate, numberOfPayments);

    printf("\nThank you for using the C Mortgage Calculator!\n");
    return 0;
}