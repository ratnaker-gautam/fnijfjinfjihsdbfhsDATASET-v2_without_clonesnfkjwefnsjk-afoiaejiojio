//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <math.h>

// Function Prototypes
void displayWelcomeMessage();
void getMortgageDetails(double *principal, double *annualRate, int *years);
double calculateMonthlyPayment(double principal, double annualRate, int years);
void displayPaymentSchedule(double principal, double annualRate, int years, double monthlyPayment);

int main() {
    double principal, annualRate, monthlyPayment;
    int years;

    displayWelcomeMessage();
    getMortgageDetails(&principal, &annualRate, &years);
    
    monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    printf("\nYour monthly payment will be: %.2f\n", monthlyPayment);
    displayPaymentSchedule(principal, annualRate, years, monthlyPayment);

    return 0;
}

void displayWelcomeMessage() {
    printf("Welcome to the Brave Mortgage Calculator!\n");
    printf("Let's take control of your financial future.\n\n");
}

void getMortgageDetails(double *principal, double *annualRate, int *years) {
    printf("Enter the principal amount of the loan: ");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualRate);
    
    printf("Enter the term of the loan in years: ");
    scanf("%d", years);
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = (annualRate / 100) / 12;
    int numberOfPayments = years * 12;
    
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
}

void displayPaymentSchedule(double principal, double annualRate, int years, double monthlyPayment) {
    printf("\n--- Payment Schedule ---\n");
    printf("Year\tPayment\tPrincipal\tInterest\tRemaining Balance\n");

    double remainingBalance = principal;
    double monthlyRate = (annualRate / 100) / 12;

    for (int month = 1; month <= years * 12; month++) {
        double interestPayment = remainingBalance * monthlyRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        if (remainingBalance < 0) {
            remainingBalance = 0; // To avoid negative balance
        }

        if (month % 12 == 0) {
            printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", 
                   month / 12, monthlyPayment, principalPayment, interestPayment, remainingBalance);
        }
    }
    
    printf("\nThank you for using the Brave Mortgage Calculator!\n");
    printf("May your financial journey be prosperous and bold!\n");
}