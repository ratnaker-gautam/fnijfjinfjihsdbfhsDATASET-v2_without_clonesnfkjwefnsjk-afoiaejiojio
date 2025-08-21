//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function Declarations
void calculateMonthlyPayment(double principal, double annualInterestRate, int years);
void displayMenu();
void getInput(double *principal, double *annualInterestRate, int *years);
void printAmortizationSchedule(double principal, double monthlyPayment, double annualInterestRate, int years);

// Main Function
int main() {
    double principal;
    double annualInterestRate;
    int years;
    int choice;

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                getInput(&principal, &annualInterestRate, &years);
                calculateMonthlyPayment(principal, annualInterestRate, years);
                break;
            case 2:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

// Function to calculate and display the monthly payment
void calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment;

    // Calculate monthly payment using the formula
    monthlyPayment = principal * (monthlyInterestRate * pow(1 + monthlyInterestRate, numberOfPayments)) /
                     (pow(1 + monthlyInterestRate, numberOfPayments) - 1);

    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printAmortizationSchedule(principal, monthlyPayment, annualInterestRate, years);
}

// Function to display the main menu
void displayMenu() {
    printf("\n--- Mortgage Calculator ---\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Exit\n");
}

// Function to get inputs for principal, interest rate, and years
void getInput(double *principal, double *annualInterestRate, int *years) {
    printf("Enter Principal Amount: ");
    scanf("%lf", principal);
    printf("Enter Annual Interest Rate (%%): ");
    scanf("%lf", annualInterestRate);
    printf("Enter Number of Years: ");
    scanf("%d", years);
}

// Function to print the amortization schedule
void printAmortizationSchedule(double principal, double monthlyPayment, double annualInterestRate, int years) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    double balance = principal;
    int numberOfPayments = years * 12;

    printf("\nAmortization Schedule:\n");
    printf("Payment\t\tPrincipal\tInterest\tBalance\n");

    for (int i = 1; i <= numberOfPayments; i++) {
        double interest = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;

        printf("%d\t\t$%.2f\t\t$%.2f\t\t$%.2f\n", i, principalPayment, interest, balance < 0 ? 0 : balance);
    }
}