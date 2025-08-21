//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    double payment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
    return payment;
}

void displayAmortizationSchedule(double principal, double annualRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    double monthlyRate = annualRate / 100 / 12;
    double outstandingBalance = principal;

    printf("\nAmortization Schedule:\n");
    printf("%-15s %-15s %-15s %-15s %-15s\n", "Payment#", "Principal", "Interest", "Total Payment", "Balance");
    
    for (int i = 1; i <= years * 12; i++) {
        double interestPayment = outstandingBalance * monthlyRate;
        double principalPayment = monthlyPayment - interestPayment;

        if (outstandingBalance < principalPayment) {
            principalPayment = outstandingBalance;
        }

        outstandingBalance -= principalPayment;

        printf("%-15d %-15.2f %-15.2f %-15.2f %-15.2f\n", 
               i, principalPayment, interestPayment, monthlyPayment, outstandingBalance < 0 ? 0 : outstandingBalance);
    }
}

void calculateAndDisplayMortgage() {
    double principal;
    double annualRate;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Enter the loan principal amount: ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &annualRate);
    printf("Enter the number of years for the mortgage: ");
    scanf("%d", &years);

    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    printf("\nYour monthly payment is: %.2f\n", monthlyPayment);

    int choice;
    printf("Would you like to see the amortization schedule? (1 for Yes, 0 for No): ");
    scanf("%d", &choice);
    if (choice == 1) {
        displayAmortizationSchedule(principal, annualRate, years);
    } else {
        printf("Thank you for using the Mortgage Calculator!\n");
    }
}

int main() {
    calculateAndDisplayMortgage();
    return 0;
}