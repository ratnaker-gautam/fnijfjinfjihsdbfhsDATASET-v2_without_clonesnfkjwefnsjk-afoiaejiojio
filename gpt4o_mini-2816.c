//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: visionary
#include <stdio.h>
#include <math.h>

void displayHeader() {
    printf("===================================\n");
    printf("       Mortgage Calculator        \n");
    printf("===================================\n\n");
    printf("Welcome to the Mortgage Calculator.\n");
    printf("Let’s embark on a journey to unveil the future of your dreams!\n\n");
}

float calculateMonthlyPayment(float principal, float annualRate, int years) {
    float monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    return (principal * monthlyRate) / (1 - pow((1 + monthlyRate), -totalPayments));
}

void displayResults(float monthlyPayment, float totalPayment, float totalInterest) {
    printf("Your monthly payment is: $%.2f\n", monthlyPayment);
    printf("Total payment over the life of the loan: $%.2f\n", totalPayment);
    printf("Total interest paid over the life of the loan: $%.2f\n", totalInterest);
}

void gatherInput(float *principal, float *annualRate, int *years) {
    printf("Enter the principal amount (Loan Amount): $");
    scanf("%f", principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%f", annualRate);
    printf("Enter the term of the loan (in years): ");
    scanf("%d", years);
}

int main() {
    float principal, annualRate, monthlyPayment, totalPayment, totalInterest;
    int years;
    
    displayHeader();
    gatherInput(&principal, &annualRate, &years);
    
    monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    totalPayment = monthlyPayment * years * 12;
    totalInterest = totalPayment - principal;
    
    displayResults(monthlyPayment, totalPayment, totalInterest);
    
    printf("\nThank you for using the Mortgage Calculator!\n");
    printf("May your financial future flourish like a garden in spring.\n");
    
    return 0;
}