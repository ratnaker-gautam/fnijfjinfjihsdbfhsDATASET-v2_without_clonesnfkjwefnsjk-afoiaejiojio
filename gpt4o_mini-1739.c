//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: genius
#include <stdio.h>
#include <math.h>

void clearBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double numerator = principal * monthlyInterestRate * pow(1 + monthlyInterestRate, numberOfPayments);
    double denominator = pow(1 + monthlyInterestRate, numberOfPayments) - 1;
    return numerator / denominator;
}

void displayAmortizationSchedule(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double balance = principal;

    printf("\nAmortization Schedule:\n");
    printf("-------------------------------------------------\n");
    printf("Payment#\tPrincipal\tInterest\tBalance\n");
    printf("-------------------------------------------------\n");

    for (int paymentNumber = 1; paymentNumber <= numberOfPayments; paymentNumber++) {
        double interestPayment = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        balance -= principalPayment;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\n", paymentNumber, principalPayment, interestPayment, balance);
        
        if (balance < 0) {
            balance = 0.0; // Ensure balance does not go negative
        }
    }
    printf("-------------------------------------------------\n");
}

void mortgageCalculator() {
    double principal;
    double annualInterestRate;
    int years;

    printf("Welcome to the Genius Mortgage Calculator!\n");

    printf("Enter the loan principal amount ($): ");
    while (scanf("%lf", &principal) != 1 || principal <= 0) {
        clearBuffer();
        printf("Please enter a valid principal amount greater than 0: ");
    }

    printf("Enter the annual interest rate (%%): ");
    while (scanf("%lf", &annualInterestRate) != 1 || annualInterestRate <= 0) {
        clearBuffer();
        printf("Please enter a valid interest rate greater than 0: ");
    }

    printf("Enter the number of years for the loan: ");
    while (scanf("%d", &years) != 1 || years <= 0) {
        clearBuffer();
        printf("Please enter a valid number of years greater than 0: ");
    }

    int numberOfPayments = years * 12; // Total monthly payments
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);

    printf("\nYour Monthly Payment is: $%.2f\n", monthlyPayment);
    displayAmortizationSchedule(principal, annualInterestRate, numberOfPayments);
}

int main() {
    mortgageCalculator();
    return 0;
}