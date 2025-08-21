//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: curious
#include <stdio.h>
#include <math.h>

void displayIntro() {
    printf("Welcome to the Curious C Mortgage Calculator!\n");
    printf("Prepare to embark on a mathematical journey to understand your mortgage better.\n\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

void displayResults(double principal, double monthlyPayment, int years) {
    int totalPayments = years * 12;
    double totalPayment = monthlyPayment * totalPayments;
    double totalInterest = totalPayment - principal;

    printf("\nHere are your mortgage details:\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payments Made: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

void inputAndCalculateMortgage() {
    double principal;
    double annualInterestRate;
    int years;

    printf("Please enter the principal loan amount: $");
    scanf("%lf", &principal);
    printf("Now, what's the annual interest rate (in percentage)? ");
    scanf("%lf", &annualInterestRate);
    printf("Finally, over how many years do you wish to take this mortgage? ");
    scanf("%d", &years);

    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    displayResults(principal, monthlyPayment, years);
}

void thankYou() {
    printf("\nThank you for using the Curious C Mortgage Calculator!\n");
    printf("May your financial adventures be prosperous and enlightening.\n");
}

int main() {
    displayIntro();
    inputAndCalculateMortgage();
    thankYou();
    return 0;
}