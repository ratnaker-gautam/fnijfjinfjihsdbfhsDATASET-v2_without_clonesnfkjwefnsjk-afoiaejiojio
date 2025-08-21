//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void clearInputBuffer();
double calculateMonthlyPayment(double principal, double annualInterestRate, int years);
void displayAmortizationSchedule(double principal, double annualInterestRate, int years);
void promptUserForInput(double *principal, double *annualInterestRate, int *years);

int main() {
    double principal, annualInterestRate;
    int years;

    // Prompt user for input and validate
    promptUserForInput(&principal, &annualInterestRate, &years);

    // Calculate and display monthly payments
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    printf("Monthly Payment: %.2f\n", monthlyPayment);

    // Display amortization schedule
    displayAmortizationSchedule(principal, annualInterestRate, years);
    
    return 0;
}

void clearInputBuffer() {
    while (getchar() != '\n'); // Clear input buffer
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    if (annualInterestRate <= 0) {
        return principal / (years * 12); // If interest rate is 0, just return simple division
    }
    
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;
    double denominator = pow(1 + monthlyInterestRate, totalPayments) - 1;
    
    double monthlyPayment = (monthlyInterestRate + (monthlyInterestRate / denominator)) * principal;
    return monthlyPayment;
}

void displayAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double balance = principal;
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    
    printf("\nAmortization Schedule:\n");
    printf("Payment\t\tInterest\tPrincipal\tBalance\n");
    
    for (int i = 1; i <= years * 12; i++) {
        double interestPayment = balance * monthlyInterestRate;
        double principalRepayment = monthlyPayment - interestPayment;
        balance -= principalRepayment;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\n", i, interestPayment, principalRepayment, balance);
    }
}

void promptUserForInput(double *principal, double *annualInterestRate, int *years) {
    printf("Welcome to the Mortgage Calculator!\n");
    
    // Get loan principal
    do {
        printf("Enter the loan principal amount: ");
        if (scanf("%lf", principal) != 1) {
            clearInputBuffer(); // Clear invalid input
            printf("Invalid input. Please enter a valid number.\n");
        } else if (*principal <= 0) {
            printf("Principal must be greater than 0. Please try again.\n");
        }
    } while (*principal <= 0);

    // Get annual interest rate
    do {
        printf("Enter the annual interest rate (in percentage): ");
        if (scanf("%lf", annualInterestRate) != 1) {
            clearInputBuffer(); // Clear invalid input
            printf("Invalid input. Please enter a valid number.\n");
        } else if (*annualInterestRate < 0) {
            printf("Interest rate cannot be negative. Please try again.\n");
        }
    } while (*annualInterestRate < 0);

    // Get loan term in years
    do {
        printf("Enter the term of the loan in years: ");
        if (scanf("%d", years) != 1) {
            clearInputBuffer(); // Clear invalid input
            printf("Invalid input. Please enter a valid number.\n");
        } else if (*years <= 0) {
            printf("Loan term must be greater than 0. Please try again.\n");
        }
    } while (*years <= 0);
}