//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: peaceful
#include <stdio.h>
#include <math.h>

void displayInstructions() {
    printf("Welcome to the Tranquil Mortgage Calculator!\n");
    printf("This program helps you calculate your monthly mortgage payments in a peaceful and efficient way.\n");
    printf("Please provide the following information to begin your journey:\n\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12; // Convert annual rate to monthly and percentage to decimal
    int totalPayments = years * 12; // Total number of monthly payments

    // Calculate the monthly payment using the formula
    double monthlyPayment;
    if (annualInterestRate == 0) {
        // Handle the case of zero interest rate
        monthlyPayment = principal / totalPayments;
    } else {
        monthlyPayment = principal * (monthlyInterestRate * pow((1 + monthlyInterestRate), totalPayments)) /
                         (pow((1 + monthlyInterestRate), totalPayments) - 1);
    }
    return monthlyPayment;
}

void getUserInput(double *principal, double *annualInterestRate, int *years) {
    printf("Enter the loan principal (amount you want to borrow): ");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);
    
    printf("Enter the loan term (in years): ");
    scanf("%d", years);
}

void displayResults(double monthlyPayment) {
    printf("\nYour monthly mortgage payment is: $%.2lf\n", monthlyPayment);
    printf("Wishing you a peaceful financial journey ahead!\n");
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    displayInstructions();
    getUserInput(&principal, &annualInterestRate, &years);

    // Calculate the monthly payment in a calm manner
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    displayResults(monthlyPayment);

    printf("\nThank you for using the Tranquil Mortgage Calculator. May your future be bright and serene!\n");
    return 0;
}