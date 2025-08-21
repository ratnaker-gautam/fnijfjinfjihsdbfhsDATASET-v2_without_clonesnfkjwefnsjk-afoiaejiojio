//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: introspective
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("========================================\n");
    printf("          Mortgage Calculator           \n");
    printf("========================================\n");
}

void getInput(double *principal, double *annualRate, int *years) {
    printf("Enter the principal amount: ");
    scanf("%lf", principal);

    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualRate);

    printf("Enter the number of years for the loan: ");
    scanf("%d", years);
}

double calculateMonthlyRate(double annualRate) {
    return (annualRate / 100) / 12;
}

int calculateTotalPayments(int years) {
    return years * 12;
}

double calculateMonthlyPayment(double principal, double monthlyRate, int totalPayments) {
    if (monthlyRate == 0) {
        return principal / totalPayments;  // For zero interest rate
    }
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
}

void displayResults(double principal, double annualRate, int years, double monthlyPayment) {
    printf("========================================\n");
    printf("              Payment Summary           \n");
    printf("========================================\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
}

void displayGoodbyeMessage() {
    printf("========================================\n");
    printf("          Thank You for Using!        \n");
    printf("========================================\n");
}

int main() {
    double principal, annualRate, monthlyRate, monthlyPayment;
    int years, totalPayments;

    displayWelcomeMessage();
    
    getInput(&principal, &annualRate, &years);
    
    monthlyRate = calculateMonthlyRate(annualRate);
    totalPayments = calculateTotalPayments(years);
    monthlyPayment = calculateMonthlyPayment(principal, monthlyRate, totalPayments);
    
    displayResults(principal, annualRate, years, monthlyPayment);
    
    displayGoodbyeMessage();

    return 0;
}