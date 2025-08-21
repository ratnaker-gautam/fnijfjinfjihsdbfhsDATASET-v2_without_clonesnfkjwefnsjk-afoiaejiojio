//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: expert-level
#include <stdio.h>
#include <math.h>

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 12 / 100; // Convert annual rate to monthly and percentage to decimal
    int totalPayments = years * 12; // Total monthly payments
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
}

double calculateTotalPayment(double monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

double calculateTotalInterest(double totalPayment, double principal) {
    return totalPayment - principal;
}

void displayResults(double monthlyPayment, double totalPayment, double totalInterest) {
    printf("\n--- Mortgage Payment Summary ---\n");
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

int main() {
    double principal, annualRate;
    int years;
    char continueCalculation;

    do {
        printf("Enter the principal loan amount ($): ");
        while (scanf("%lf", &principal) != 1 || principal <= 0) {
            printf("Invalid input. Please enter a positive number: ");
            clearInputBuffer();
        }

        printf("Enter annual interest rate (%%): ");
        while (scanf("%lf", &annualRate) != 1 || annualRate <= 0) {
            printf("Invalid input. Please enter a positive number: ");
            clearInputBuffer();
        }

        printf("Enter loan term in years: ");
        while (scanf("%d", &years) != 1 || years <= 0) {
            printf("Invalid input. Please enter a positive integer: ");
            clearInputBuffer();
        }

        double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
        double totalPayment = calculateTotalPayment(monthlyPayment, years);
        double totalInterest = calculateTotalInterest(totalPayment, principal);

        displayResults(monthlyPayment, totalPayment, totalInterest);

        printf("\nWould you like to calculate another mortgage? (y/n): ");
        clearInputBuffer(); // Clear buffer before reading a character
        scanf("%c", &continueCalculation);

    } while (continueCalculation == 'y' || continueCalculation == 'Y');

    printf("\nThank you for using the Mortgage Calculator!\n");
    return 0;
}