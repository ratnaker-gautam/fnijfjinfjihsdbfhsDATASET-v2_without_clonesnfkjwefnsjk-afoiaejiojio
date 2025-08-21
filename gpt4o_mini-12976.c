//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: innovative
#include <stdio.h>
#include <math.h>

// Function prototypes
void displayWelcomeMessage();
void getUserInput(double* principal, double* annualInterestRate, int* years);
double calculateMonthlyPayment(double principal, double monthlyInterestRate, int totalMonths);
void displayResults(double monthlyPayment, double totalPayment, double totalInterest);

// Main Function
int main() {
    double principal;
    double annualInterestRate;
    int years;

    displayWelcomeMessage();
    getUserInput(&principal, &annualInterestRate, &years);

    double monthlyInterestRate = annualInterestRate / 100.0 / 12.0;
    int totalMonths = years * 12;

    double monthlyPayment = calculateMonthlyPayment(principal, monthlyInterestRate, totalMonths);
    double totalPayment = monthlyPayment * totalMonths;
    double totalInterest = totalPayment - principal;

    displayResults(monthlyPayment, totalPayment, totalInterest);

    return 0;
}

// Function to display the welcome message
void displayWelcomeMessage() {
    printf("==================================\n");
    printf("       Mortgage Calculator        \n");
    printf("==================================\n");
    printf("Welcome! This tool will help you\n");
    printf("calculate your monthly mortgage\n");
    printf("payment based on your inputs.\n");
    printf("==================================\n");
}

// Function to get user input
void getUserInput(double* principal, double* annualInterestRate, int* years) {
    printf("Enter loan principal amount (e.g., 250000): ");
    scanf("%lf", principal);

    printf("Enter annual interest rate (e.g., 5 for 5%%): ");
    scanf("%lf", annualInterestRate);

    printf("Enter number of years for the loan (e.g., 30): ");
    scanf("%d", years);

    printf("\n");
}

// Function to calculate the monthly payment
double calculateMonthlyPayment(double principal, double monthlyInterestRate, int totalMonths) {
    if (monthlyInterestRate == 0) {
        return principal / totalMonths; // In case of 0 interest rate
    }
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalMonths));
}

// Function to display the results
void displayResults(double monthlyPayment, double totalPayment, double totalInterest) {
    printf("==================================\n");
    printf("                 Results           \n");
    printf("==================================\n");
    printf("Monthly Payment: %.2f\n", monthlyPayment);
    printf("Total Payment over the life of the loan: %.2f\n", totalPayment);
    printf("Total Interest Paid: %.2f\n", totalInterest);
    printf("==================================\n");
}