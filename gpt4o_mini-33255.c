//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: lively
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("====================================\n");
    printf("  Welcome to the Mortgage Calculator  \n");
    printf("====================================\n");
    printf("Let us help you calculate your monthly payments!\n\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;  // Convert annual rate to a monthly decimal rate
    int numberOfPayments = years * 12;            // Total number of payments

    if (annualRate == 0) {
        return principal / numberOfPayments;       // Handle special case for zero interest rate
    }

    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

void printAmortizationSchedule(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);

    printf("\nAmortization Schedule:\n");
    printf("Payment#\tPrincipal\tInterest\tBalance\n");

    double balance = principal;

    for (int i = 1; i <= numberOfPayments; i++) {
        double interest = balance * monthlyRate;
        double principalComponent = monthlyPayment - interest;
        balance -= principalComponent;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\n", i, principalComponent, interest, balance);
    }
}

int main() {
    displayWelcomeMessage();

    double principal;
    double annualRate;
    int years;

    printf("Enter the loan amount (Principal): ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (in percent): ");
    scanf("%lf", &annualRate);
    printf("Enter the term of the loan (in years): ");
    scanf("%d", &years);

    printf("\nCalculating your monthly payment...\n");
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    printf("Your monthly payment is: %.2f\n", monthlyPayment);

    // Ask if the user wants an amortization schedule
    char choice;
    printf("Would you like to see the amortization schedule? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        printAmortizationSchedule(principal, annualRate, years);
    } else {
        printf("\nThank you for using the Mortgage Calculator. Have a great day!\n");
    }

    return 0;
}