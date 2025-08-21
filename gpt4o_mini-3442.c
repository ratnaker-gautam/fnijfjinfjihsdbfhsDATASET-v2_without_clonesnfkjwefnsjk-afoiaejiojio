//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: calm
#include <stdio.h>
#include <math.h>

void printAmortizationSchedule(double principal, double monthlyPayment, double interestRate, int months) {
    printf("\nAmortization Schedule:\n");
    printf("Month\tPayment\t\tPrincipal\tInterest\tBalance\n");
    
    double balance = principal;
    for (int month = 1; month <= months; ++month) {
        double interestPayment = balance * (interestRate / 100 / 12);
        double principalPayment = monthlyPayment - interestPayment;
        balance -= principalPayment;

        printf("%d\t%.2f\t%.2f\t\t%.2f\t\t%.2f\n", month, monthlyPayment, principalPayment, interestPayment, balance);
    }
}

void calculateMortgage(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int months = years * 12;
    
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -months));
    
    printf("\nMonthly Payment: %.2f\n", monthlyPayment);
    printAmortizationSchedule(principal, monthlyPayment, annualRate, months);
}

int main() {
    double principal;
    double annualRate;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount (loan amount): ");
    scanf("%lf", &principal);

    printf("Please enter the annual interest rate (as a percentage): ");
    scanf("%lf", &annualRate);

    printf("Please enter the loan term (in years): ");
    scanf("%d", &years);

    if (principal <= 0 || annualRate < 0 || years <= 0) {
        printf("Invalid input. All values must be positive.");
        return 1;
    }

    calculateMortgage(principal, annualRate, years);
    
    printf("\nThank you for using the Mortgage Calculator! Have a great day!\n");

    return 0;
}