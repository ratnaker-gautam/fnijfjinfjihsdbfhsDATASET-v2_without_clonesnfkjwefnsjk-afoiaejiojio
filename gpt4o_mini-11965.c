//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Dennis Ritchie
#include <stdio.h>
#include <math.h>

void printIntro() {
    printf("========================================\n");
    printf("          Mortgage Calculator           \n");
    printf("========================================\n");
    printf("This program helps you calculate your monthly mortgage payments.\n");
    printf("========================================\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int termYears) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = termYears * 12;
    
    if (annualRate == 0.0) {
        return principal / numberOfPayments;
    }
    
    double monthlyPayment = (principal * monthlyRate) /
                            (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

void displayAmortizationSchedule(double principal, double annualRate, int termYears) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, termYears);
    double monthlyRate = annualRate / 100 / 12;
    double balance = principal;

    printf("\nAmortization Schedule:\n");
    printf("--------------------------------------------------\n");
    printf("%-10s %-15s %-15s %-15s %-15s\n", "Payment#", "Payment", "Principal", "Interest", "Balance");
    printf("--------------------------------------------------\n");

    for (int i = 1; i <= termYears * 12; i++) {
        double interest = balance * monthlyRate;
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;

        printf("%-10d $%-14.2f $%-14.2f $%-14.2f $%-14.2f\n",
               i, monthlyPayment, principalPayment, interest, balance);
    }
    printf("--------------------------------------------------\n");
}

int main() {
    double principal, annualRate;
    int termYears;

    printIntro();

    printf("Enter the loan amount (principal): ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);
    printf("Enter the term of the loan (in years): ");
    scanf("%d", &termYears);

    if (principal <= 0 || annualRate < 0 || termYears <= 0) {
        printf("Invalid input. Please enter positive values for principal and term.\n");
        return 1;
    }

    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, termYears);
    
    printf("\nYour monthly payment will be: $%.2f\n", monthlyPayment);
    displayAmortizationSchedule(principal, annualRate, termYears);

    return 0;
}