//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: complete
#include <stdio.h>
#include <math.h>

void clearBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double monthlyPayment = principal * (monthlyInterestRate * pow(1 + monthlyInterestRate, numberOfPayments)) / (pow(1 + monthlyInterestRate, numberOfPayments) - 1);
    return monthlyPayment;
}

void displayAmortizationSchedule(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double remainingBalance = principal;

    printf("\nAmortization Schedule:\n");
    printf("-----------------------------------------------------\n");
    printf(" Payment # |   Payment   |   Principal  |   Interest   | Remaining Balance \n");
    printf("-----------------------------------------------------\n");

    for (int i = 1; i <= numberOfPayments; i++) {
        double interest = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interest;
        remainingBalance -= principalPayment;

        printf("    %3d    |  %9.2f  |   %9.2f  |   %9.2f  |   %9.2f\n",
               i, monthlyPayment, principalPayment, interest, remainingBalance);
    }
    printf("-----------------------------------------------------\n");
}

int main() {
    double principal, annualInterestRate;
    int numberOfYears;
    
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the following details:\n");

    printf("Principal Amount (Loan): $");
    while (scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("Invalid input. Please enter a positive number for the principal amount: $");
        clearBuffer(); // Clear the input buffer
    }
    
    printf("Annual Interest Rate (in percentage): ");
    while (scanf("%lf", &annualInterestRate) != 1 || annualInterestRate <= 0) {
        printf("Invalid input. Please enter a positive number for the interest rate: ");
        clearBuffer(); // Clear the input buffer
    }

    printf("Loan Term (in years): ");
    while (scanf("%d", &numberOfYears) != 1 || numberOfYears <= 0) {
        printf("Invalid input. Please enter a positive integer for the loan term: ");
        clearBuffer(); // Clear the input buffer
    }
    
    int numberOfPayments = numberOfYears * 12;
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);

    printf("\nMonthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over the term: $%.2f\n", monthlyPayment * numberOfPayments);
    printf("Total Interest Paid: $%.2f\n", (monthlyPayment * numberOfPayments) - principal);

    displayAmortizationSchedule(principal, annualInterestRate, numberOfPayments);

    printf("\nThank you for using the Mortgage Calculator. Goodbye!\n");
    return 0;
}