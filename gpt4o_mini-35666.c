//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: mind-bending
#include <stdio.h>
#include <math.h>

void displayIntro() {
    printf("Welcome to the Enigmatic Mortgage Calculator!\n");
    printf("Prepare to embark on a journey through numbers and interest!\n");
    printf("Let us unveil the wonders of your mortgage mysteries.\n\n");
}

float calculateMonthlyPayment(float principal, float annualRate, int years) {
    float monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    float denominator = pow(1 + monthlyRate, numberOfPayments) - 1;

    // Avoiding division by zero
    if (denominator <= 0) {
        return 0;
    }

    return (principal * monthlyRate * pow(1 + monthlyRate, numberOfPayments)) / denominator;
}

void displayResults(float principal, float annualRate, int years, float monthlyPayment) {
    printf("\nThe ominous data you have provided:\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Term of Loan: %d years\n", years);
    printf("-----------------------------------------------\n");
    printf("Your monthly payment would be: $%.2f\n", monthlyPayment);
    printf("Prepare to repay the debt with valor!\n");
}

int main() {
    displayIntro();

    float principal, annualRate;
    int years;

    printf("Enter the principal amount (the total loan): ");
    scanf("%f", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%f", &annualRate);
    
    printf("Enter the term of the loan (in years): ");
    scanf("%d", &years);

    if (principal <= 0 || annualRate < 0 || years <= 0) {
        printf("This calculation is no illusion! Please enter valid numbers.\n");
        return 1; // Exit with error
    }

    float monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    displayResults(principal, annualRate, years, monthlyPayment);

    printf("\nIf you continue to dazzle in your payments,\n");
    printf("You shall break the chains of mortgage! Good luck on your quest!\n");
    
    return 0; // Return with success
}