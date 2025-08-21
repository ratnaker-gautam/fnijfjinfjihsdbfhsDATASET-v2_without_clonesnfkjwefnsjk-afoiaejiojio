//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: imaginative
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("***********************************************\n");
    printf("*           Welcome to the Mortgage          *\n");
    printf("*              Calculator 3000               *\n");
    printf("***********************************************\n");
    printf("\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    
    double numerator = monthlyRate * pow(1 + monthlyRate, numberOfPayments);
    double denominator = pow(1 + monthlyRate, numberOfPayments) - 1;

    return principal * numerator / denominator;
}

void displayAmortizationSchedule(double principal, double annualRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    double monthlyRate = annualRate / 100 / 12;
    double balance = principal;
    
    printf("\nAmortization Schedule:\n");
    printf("Payment\t\tInterest\tPrincipal\tBalance\n");
    
    for (int i = 1; i <= years * 12; i++) {
        double interest = balance * monthlyRate;
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;

        printf("%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", 
                monthlyPayment, interest, principalPayment, balance);
    }
}

int main() {
    displayWelcomeMessage();
    
    double principal;
    double annualRate;
    int years;

    printf("Enter the loan amount (e.g. 250000): ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (e.g. 5 for 5%%): ");
    scanf("%lf", &annualRate);

    printf("Enter the number of years for the loan (e.g. 30): ");
    scanf("%d", &years);

    printf("\nCalculating monthly payment...\n");
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);

    printf("Your monthly payment will be: %.2f\n", monthlyPayment);
    
    displayAmortizationSchedule(principal, annualRate, years);

    printf("\nThank you for using Mortgage Calculator 3000!\n");
    printf("***********************************************\n");
    return 0;
}