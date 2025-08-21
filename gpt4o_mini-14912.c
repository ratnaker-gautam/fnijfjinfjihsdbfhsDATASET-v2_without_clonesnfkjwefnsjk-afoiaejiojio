//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: realistic
#include <stdio.h>
#include <math.h>

void displayInstructions() {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("This program will calculate your monthly mortgage payment based on:\n");
    printf("1. Loan Amount (Principal)\n");
    printf("2. Annual Interest Rate (in percentage)\n");
    printf("3. Term of the Loan (in years)\n");
    printf("Please follow the prompts to enter your details.\n\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100.0 / 12.0; // converting annual rate to monthly
    int numberOfPayments = years * 12; // total number of monthly payments
    
    if (monthlyRate == 0) { // edge case for zero interest
        return principal / numberOfPayments;
    }

    double monthlyPayment = principal * (monthlyRate * pow(1 + monthlyRate, numberOfPayments)) / (pow(1 + monthlyRate, numberOfPayments) - 1);
    return monthlyPayment;
}

int main() {
    displayInstructions();
    
    double principal;
    double annualRate;
    int years;

    // Input from the user
    printf("Enter the loan amount (Principal): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);
    
    printf("Enter the term of the loan (in years): ");
    scanf("%d", &years);

    // Input validation
    if (principal <= 0 || annualRate < 0 || years <= 0) {
        printf("Invalid input! Please enter positive values only.\n");
        return 1;
    }

    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    printf("\nCalculating monthly payment...\n");
    printf("Your monthly payment will be: %.2f\n", monthlyPayment);
    
    // Detailed breakdown for the user
    double totalPayment = monthlyPayment * years * 12;
    double totalInterest = totalPayment - principal;

    printf("\nSummary:\n");
    printf("Total payments over the loan term: %.2f\n", totalPayment);
    printf("Total interest paid over the loan term: %.2f\n", totalInterest);
    printf("Thank you for using the Mortgage Calculator!\n");

    return 0;
}