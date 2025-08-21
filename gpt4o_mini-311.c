//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: excited
#include <stdio.h>
#include <math.h>

void clearScreen() {
    printf("\033[H\033[J");  // ANSI escape code to clear the terminal
}

void displayWelcomeMessage() {
    printf("********************************************\n");
    printf("*      Welcome to the Mortgage Calculator!  *\n");
    printf("********************************************\n");
    printf("Let's help you calculate your dream mortgage!\n\n");
}

void inputMortgageDetails(double *principal, double *annualRate, int *years) {
    printf("Enter the total loan amount (Principal): ");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualRate);
    printf("Enter the loan term (in years): ");
    scanf("%d", years);
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = (annualRate / 100) / 12;
    int totalPayments = years * 12;
    double denominator = pow((1 + monthlyRate), totalPayments) - 1;

    if (denominator == 0) {
        return 0;
    }

    double monthlyPayment = (principal * monthlyRate * pow((1 + monthlyRate), totalPayments)) / denominator;
    return monthlyPayment;
}

void displayResults(double principal, double annualRate, int years, double monthlyPayment) {
    printf("\nHere are your mortgage details:\n");
    printf("====================================\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("====================================\n");
}

void askForAnotherCalculation() {
    char choice;
    printf("\nWould you like to perform another calculation? (y/n): ");
    scanf(" %c", &choice);
    
    if (choice == 'y' || choice == 'Y') {
        clearScreen();
        main();
    } else {
        printf("Thank you for using the Mortgage Calculator. Goodbye!\n");
    }
}

int main() {
    clearScreen();
    displayWelcomeMessage();
    
    double principal;
    double annualRate;
    int years;
    char moreCalculations;

    do {
        inputMortgageDetails(&principal, &annualRate, &years);
        
        double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
        displayResults(principal, annualRate, years, monthlyPayment);
        
        askForAnotherCalculation();
        
    } while (moreCalculations == 'y' || moreCalculations == 'Y');

    return 0;
}