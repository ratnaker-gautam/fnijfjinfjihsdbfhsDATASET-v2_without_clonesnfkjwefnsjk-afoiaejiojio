//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: excited
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMortgage(double loanAmount, double annualInterestRate, int loanTermYears) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalMonths = loanTermYears * 12;

    double monthlyPayment = (loanAmount * monthlyInterestRate) / 
                            (1 - pow((1 + monthlyInterestRate), -totalMonths));
    
    return monthlyPayment;
}

// Function to display an introductory message
void displayIntro() {
    printf("============================================\n");
    printf("          Welcome to the Mortgage Calculator!\n");
    printf("============================================\n");
    printf("   Let's help you calculate your monthly payment!\n");
    printf("============================================\n\n");
}

// Function to get user input
void getUserInput(double *loanAmount, double *annualInterestRate, int *loanTermYears) {
    printf("Please enter the loan amount: $");
    scanf("%lf", loanAmount);

    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);

    printf("Please enter the loan term (in years): ");
    scanf("%d", loanTermYears);
}

// Function to display results
void displayResults(double loanAmount, double annualInterestRate, int loanTermYears, double monthlyPayment) {
    printf("\n============================================\n");
    printf("               Mortgage Summary\n");
    printf("============================================\n");
    printf("Loan Amount:         $%.2f\n", loanAmount);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term:          %d years\n", loanTermYears);
    printf("--------------------------------------------\n");
    printf("Monthly Payment:     $%.2f\n", monthlyPayment);
    printf("============================================\n");
}

// Main function
int main() {
    double loanAmount, annualInterestRate;
    int loanTermYears;

    displayIntro();
    getUserInput(&loanAmount, &annualInterestRate, &loanTermYears);

    // Calculate the monthly payment
    double monthlyPayment = calculateMortgage(loanAmount, annualInterestRate, loanTermYears);

    // Display results
    displayResults(loanAmount, annualInterestRate, loanTermYears, monthlyPayment);

    printf("\nThank you for using the Mortgage Calculator! Have a great day!\n\n");
    return 0;
}