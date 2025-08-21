//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: excited
#include <stdio.h>
#include <math.h>

void welcomeMessage() {
    printf("******************************************\n");
    printf("** Welcome to the 📊 Mortgage Calculator! **\n");
    printf("******************************************\n");
    printf("This program will help you calculate your monthly mortgage payment.\n");
    printf("Let's get started! 🚀\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    // Using the formula for monthly mortgage payment
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

void getInput(double *principal, double *annualRate, int *years) {
    printf("Enter the principal (loan amount): $");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualRate);
    
    printf("Enter the term of the loan (in years): ");
    scanf("%d", years);
}

void displayResult(double monthlyPayment) {
    printf("******************************************\n");
    printf("Your monthly mortgage payment is: $%.2f\n", monthlyPayment);
    printf("******************************************\n");
}

void calculateAndDisplayPayment(double principal, double annualRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    displayResult(monthlyPayment);
}

int main() {
    double principal = 0.0;
    double annualRate = 0.0;
    int years = 0;

    welcomeMessage();

    getInput(&principal, &annualRate, &years);
    
    calculateAndDisplayPayment(principal, annualRate, years);

    printf("💡 Note: This calculation does not include taxes and insurance!\n");
    printf("Thank you for using the Mortgage Calculator! Have a great day! 😊\n");

    return 0;
}