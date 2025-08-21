//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: light-weight
#include <stdio.h>
#include <math.h>

void displayMenu();
double calculateMonthlyPayment(double principal, double annualRate, int years);
void printResults(double monthlyPayment, double totalPayment, double totalInterest);

int main() {
    double principal, annualRate, monthlyPayment, totalPayment, totalInterest;
    int years;

    displayMenu();

    // Input the Principal amount
    printf("Enter the loan amount (principal): ");
    while (scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("Invalid input. Please enter a positive number for the loan amount: ");
        while(getchar() != '\n'); // Clear the invalid input
    }

    // Input the Annual Interest Rate
    printf("Enter the annual interest rate (in percentage): ");
    while (scanf("%lf", &annualRate) != 1 || annualRate < 0) {
        printf("Invalid input. Please enter a non-negative number for the annual interest rate: ");
        while(getchar() != '\n'); // Clear the invalid input
    }

    // Input the number of years
    printf("Enter the number of years for the loan: ");
    while (scanf("%d", &years) != 1 || years <= 0) {
        printf("Invalid input. Please enter a positive integer for the number of years: ");
        while(getchar() != '\n'); // Clear the invalid input
    }

    // Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    // Total payment and total interest
    totalPayment = monthlyPayment * years * 12;
    totalInterest = totalPayment - principal;

    // Print the results
    printResults(monthlyPayment, totalPayment, totalInterest);

    return 0;
}

void displayMenu() {
    printf("==================================\n");
    printf("     Mortgage Calculator          \n");
    printf("==================================\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12; // Convert annual rate to monthly and percentage to decimal
    int numberOfPayments = years * 12;

    if (annualRate == 0) 
        return principal / numberOfPayments; // If interest rate is 0, simply divide by number of payments

    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

void printResults(double monthlyPayment, double totalPayment, double totalInterest) {
    printf("==================================\n");
    printf("Mortgage Payment Summary           \n");
    printf("==================================\n");
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over the life of the loan: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("==================================\n");
}