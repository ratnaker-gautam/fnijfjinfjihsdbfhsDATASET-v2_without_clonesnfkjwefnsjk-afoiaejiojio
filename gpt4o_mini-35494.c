//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: modular
#include <stdio.h>
#include <math.h>

// Function prototypes
void displayWelcomeMessage();
void getInputs(double *principal, double *annualInterestRate, int *years);
double calculateMonthlyPayment(double principal, double monthlyInterestRate, int numberOfPayments);
void displayResults(double monthlyPayment, double totalPayment, double totalInterest);

int main() {
    double principal, annualInterestRate, monthlyInterestRate, monthlyPayment, totalPayment, totalInterest;
    int years, numberOfPayments;

    displayWelcomeMessage();
    getInputs(&principal, &annualInterestRate, &years);

    monthlyInterestRate = annualInterestRate / 100 / 12;
    numberOfPayments = years * 12;

    monthlyPayment = calculateMonthlyPayment(principal, monthlyInterestRate, numberOfPayments);
    totalPayment = monthlyPayment * numberOfPayments;
    totalInterest = totalPayment - principal;

    displayResults(monthlyPayment, totalPayment, totalInterest);

    return 0;
}

// Function to display a welcome message
void displayWelcomeMessage() {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("This program will help you compute your monthly mortgage payment.\n");
    printf("Please enter the required information.\n");
}

// Function to get user inputs
void getInputs(double *principal, double *annualInterestRate, int *years) {
    printf("Enter the principal amount (loan amount): ");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);
    printf("Enter the number of years for the loan: ");
    scanf("%d", years);
}

// Function to calculate the monthly payment
double calculateMonthlyPayment(double principal, double monthlyInterestRate, int numberOfPayments) {
    if (monthlyInterestRate == 0) {
        return principal / numberOfPayments;
    }
    double monthlyPayment = principal * (monthlyInterestRate * pow((1 + monthlyInterestRate), numberOfPayments)) /
                            (pow((1 + monthlyInterestRate), numberOfPayments) - 1);
    return monthlyPayment;
}

// Function to display the results
void displayResults(double monthlyPayment, double totalPayment, double totalInterest) {
    printf("\nMortgage Payment Summary:\n");
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}