//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <math.h>

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear the screen
}

void printHeader() {
    printf("==========================\n");
    printf("    MORTGAGE CALCULATOR   \n");
    printf("==========================\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

void getInput(double *principal, double *annualInterestRate, int *years) {
    printf("Enter loan principal (amount borrowed): ");
    scanf("%lf", principal);
    
    printf("Enter annual interest rate (as a percentage): ");
    scanf("%lf", annualInterestRate);
    
    printf("Enter loan term (in years): ");
    scanf("%d", years);
}

void displayResults(double monthlyPayment, double principal, double annualInterestRate, int years) {
    double totalPayment = monthlyPayment * years * 12;
    double totalInterest = totalPayment - principal;

    printf("\n==========================\n");
    printf("Loan Amount: $%.2f\n", principal);
    printf("Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", years);
    printf("--------------------------\n");
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("==========================\n");
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    clearScreen();
    printHeader();
    
    // Loop to allow multiple calculations
    char continueCalculation;
    do {
        getInput(&principal, &annualInterestRate, &years);
        
        double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
        displayResults(monthlyPayment, principal, annualInterestRate, years);
        
        printf("Would you like to perform another calculation? (y/n): ");
        scanf(" %c", &continueCalculation);
        
    } while (continueCalculation == 'y' || continueCalculation == 'Y');

    printf("Thank you for using the Mortgage Calculator!\n");
    return 0;
}