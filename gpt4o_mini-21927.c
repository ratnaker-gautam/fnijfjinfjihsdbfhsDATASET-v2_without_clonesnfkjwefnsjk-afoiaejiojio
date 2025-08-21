//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: creative
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("=========================================\n");
    printf("    Welcome to the Mortgage Calculator   \n");
    printf("=========================================\n");
    printf("Calculate your home mortgage payments easily!\n\n");
}

void getUserInputs(double *principal, double *annualRate, int *years) {
    printf("Enter the principal loan amount: $");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualRate);
    
    printf("Enter the loan term (in years): ");
    scanf("%d", years);
}

double calculateMonthlyRate(double annualRate) {
    return annualRate / (12 * 100); // Convert annual rate to monthly and percentage to decimal
}

double calculateNumberOfPayments(int years) {
    return years * 12; // Total number of monthly payments
}

double calculateMonthlyPayment(double principal, double monthlyRate, double numberOfPayments) {
    if (monthlyRate == 0) {
        return principal / numberOfPayments; // If no interest, simple division
    }
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
}

void displayPaymentSchedule(double principal, double monthlyPayment, double monthlyRate, int numberOfPayments) {
    printf("\n==========================\n");
    printf("  Amortization Schedule   \n");
    printf("==========================\n");
    printf(" Month\tPrincipal\tInterest\tBalance\n");
    printf("===============================================\n");

    double balance = principal;
    for (int month = 1; month <= numberOfPayments; month++) {
        double interest = balance * monthlyRate;
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;

        printf("%3d\t%.2f\t\t%.2f\t\t%.2f\n", month, principalPayment, interest, balance < 0 ? 0 : balance);
    }
    printf("===============================================\n");
}

int main() {
    double principal;
    double annualRate;
    int years;
    
    displayWelcomeMessage();
    getUserInputs(&principal, &annualRate, &years);
    
    double monthlyRate = calculateMonthlyRate(annualRate);
    double numberOfPayments = calculateNumberOfPayments(years);
    double monthlyPayment = calculateMonthlyPayment(principal, monthlyRate, numberOfPayments);
    
    printf("\nTotal monthly payment: $%.2f\n", monthlyPayment);
    
    displayPaymentSchedule(principal, monthlyPayment, monthlyRate, numberOfPayments);

    printf("\nThank you for using the Mortgage Calculator!\n");
    printf("=========================================\n");

    return 0;
}