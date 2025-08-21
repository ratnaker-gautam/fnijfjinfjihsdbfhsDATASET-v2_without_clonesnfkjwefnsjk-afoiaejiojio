//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("=====================================\n");
    printf("      Welcome to the Mortgage Calculator\n");
    printf("=====================================\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12; // Convert annual rate to monthly and percentage to decimal
    int months = years * 12; // Total number of payments

    // Calculate the monthly payment using the formula 
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -months));

    return monthlyPayment;
}

void collectUserInput(double *principal, double *annualRate, int *years) {
    printf("Enter the loan amount (Principal): ");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualRate);
    
    printf("Enter the term of the loan (in years): ");
    scanf("%d", years);
}

void displayPaymentSchedule(double principal, double monthlyPayment, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    double balance = principal;
    double totalInterestPaid = 0;
    
    printf("\nPayment Schedule:\n");
    printf("----------------------------------------------------\n");
    printf(" Month | Payment   | Interest  | Principal | Balance \n");
    printf("----------------------------------------------------\n");

    for (int month = 1; month <= years * 12; month++) {
        double interestPayment = balance * monthlyRate;
        double principalPayment = monthlyPayment - interestPayment;
        balance -= principalPayment;
        totalInterestPaid += interestPayment;

        printf(" %5d | %9.2f | %9.2f | %9.2f | %9.2f \n", 
               month, monthlyPayment, interestPayment, principalPayment, balance > 0 ? balance : 0);
    }
    
    printf("----------------------------------------------------\n");
    printf("Total Interest Paid: %.2f\n", totalInterestPaid);
    printf("Total Amount paid over the term: %.2f\n", totalInterestPaid + principal);
}

int main() {
    double principal, annualRate;
    int years;

    displayWelcomeMessage();
    collectUserInput(&principal, &annualRate, &years);

    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    printf("\nYour monthly payment will be: %.2f\n", monthlyPayment);

    displayPaymentSchedule(principal, monthlyPayment, annualRate, years);

    return 0;
}