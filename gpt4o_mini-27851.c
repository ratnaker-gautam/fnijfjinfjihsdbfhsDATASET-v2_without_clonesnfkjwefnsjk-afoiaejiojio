//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: all-encompassing
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("====================================\n");
    printf("Welcome to the Mortgage Calculator!\n");
    printf("====================================\n");
}

void getMortgageDetails(float *principal, float *annualRate, int *years) {
    printf("Please enter the principal amount (loan amount): ");
    scanf("%f", principal);
    
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%f", annualRate);
    
    printf("Please enter the number of years for the loan: ");
    scanf("%d", years);
}

float calculateMonthlyPayment(float principal, float annualRate, int years) {
    float monthlyRate = (annualRate / 100) / 12;
    int totalPayments = years * 12;
    float monthlyPayment;

    // Monthly payment formula
    if (annualRate > 0) {
        monthlyPayment = (principal * monthlyRate) / (1 - pow((1 + monthlyRate), -totalPayments));
    } else {
        monthlyPayment = principal / totalPayments;
    }

    return monthlyPayment;
}

void displayAmortizationSchedule(float principal, float annualRate, int years, float monthlyPayment) {
    printf("\nAmortization Schedule:\n");
    printf("---------------------------------------------------\n");
    printf("Payment No | Principal | Interest | Remaining Balance\n");
    printf("---------------------------------------------------\n");

    float remainingBalance = principal;
    float monthlyRate = (annualRate / 100) / 12;
    
    for (int paymentNumber = 1; paymentNumber <= years * 12; paymentNumber++) {
        float interest = remainingBalance * monthlyRate;
        float principalPayment = monthlyPayment - interest;
        remainingBalance -= principalPayment;

        printf("%10d | %9.2f | %8.2f | %15.2f\n", paymentNumber, principalPayment, interest, remainingBalance);
    }
}

void displaySummary(float principal, float annualRate, int years, float monthlyPayment) {
    printf("\nSummary:\n");
    printf("---------------------------------------------------\n");
    printf("Loan Amount (Principal):        $%.2f\n", principal);
    printf("Annual Interest Rate:           %.2f%%\n", annualRate);
    printf("Loan Term:                      %d years\n", years);
    printf("Monthly Payment:                $%.2f\n", monthlyPayment);
}

int main() {
    float principal;
    float annualRate;
    int years;

    displayWelcomeMessage();
    getMortgageDetails(&principal, &annualRate, &years);
    
    float monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    displaySummary(principal, annualRate, years, monthlyPayment);
    displayAmortizationSchedule(principal, annualRate, years, monthlyPayment);

    printf("\nThank you for using the Mortgage Calculator!\n");
    return 0;
}