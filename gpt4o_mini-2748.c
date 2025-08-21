//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: retro
#include <stdio.h>
#include <math.h>

void displayGreeting() {
    printf("****************************************\n");
    printf("*           Retro Mortgage Calculator   *\n");
    printf("****************************************\n");
    printf("Calculate your monthly mortgage payments!\n\n");
}

void displayInstructions() {
    printf("Please enter the following information:\n");
    printf("1. Loan Amount (principal)\n");
    printf("2. Annual Interest Rate (percent)\n");
    printf("3. Loan Term (in years)\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = (annualRate / 100) / 12;
    int months = years * 12;
    double denominator = pow(1 + monthlyRate, months) - 1;

    if (denominator == 0) {
        return 0;
    }

    return (principal * monthlyRate * pow(1 + monthlyRate, months)) / denominator;
}

void displayResults(double monthlyPayment, double totalPayment, double totalInterest) {
    printf("\n****************************************\n");
    printf("*           Mortgage Results            *\n");
    printf("****************************************\n");
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over the loan: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("****************************************\n");
}

void calculateAndDisplayMortgage(double principal, double annualRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    double totalPayment = monthlyPayment * years * 12;
    double totalInterest = totalPayment - principal;

    displayResults(monthlyPayment, totalPayment, totalInterest);
}

int main() {
    double principal;
    double annualRate;
    int years;

    displayGreeting();
    displayInstructions();

    printf("\nEnter Loan Amount: $");
    scanf("%lf", &principal);
    
    printf("Enter Annual Interest Rate (%%): ");
    scanf("%lf", &annualRate);
    
    printf("Enter Loan Term (in years): ");
    scanf("%d", &years);

    // Validate user inputs
    if (principal <= 0 || annualRate <= 0 || years <= 0) {
        printf("\nInvalid input! Please enter positive numbers only.\n");
        return 1;
    }

    calculateAndDisplayMortgage(principal, annualRate, years);

    printf("\nThank you for using the Retro Mortgage Calculator!\n");
    return 0;
}