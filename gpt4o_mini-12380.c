//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: cheerful
#include <stdio.h>
#include <math.h>

void welcomeMessage() {
    printf("🎉 Welcome to the Happy Mortgage Calculator! 🎉\n");
    printf("Let's help you figure out your monthly mortgage payments!\n");
    printf("------------------------------------------------------\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;
    double monthlyPayment;

    if (annualInterestRate == 0) {
        monthlyPayment = principal / totalPayments;
    } else {
        monthlyPayment = (principal * monthlyInterestRate) / 
                         (1 - pow((1 + monthlyInterestRate), -totalPayments));
    }

    return monthlyPayment;
}

void getInput(double *principal, double *annualInterestRate, int *years) {
    printf("Enter the loan principal (amount you want to borrow): $");
    scanf("%lf", principal);

    printf("Enter the annual interest rate (in percentage, e.g., 5 for 5%%): ");
    scanf("%lf", annualInterestRate);

    printf("Enter the number of years for the loan: ");
    scanf("%d", years);
}

void displayMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    printf("🎈 Your monthly payment for a loan of $%.2f at an annual interest rate of %.2f%% for %d years is: $%.2f 🎈\n", 
           principal, annualInterestRate, years, monthlyPayment);
    printf("------------------------------------------------------\n");
    printf("🎊 Thank you for using the Happy Mortgage Calculator! 🎊\n");
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    welcomeMessage();
    getInput(&principal, &annualInterestRate, &years);
    displayMonthlyPayment(principal, annualInterestRate, years);

    return 0;
}