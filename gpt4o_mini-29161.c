//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <math.h>

void displayIntro() {
    printf("Welcome to the Sherlock Holmes Mortgage Calculator!\n");
    printf("Let us deduce the best financial decision for your abode.\n\n");
}

void displayFooter() {
    printf("\nThank you for employing the deductive faculties of Sherlock Holmes\n");
    printf("to navigate the complexities of your mortgage calculations!\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

double calculateTotalPayment(double monthlyPayment, int years) {
    int numberOfPayments = years * 12;
    return monthlyPayment * numberOfPayments;
}

double calculateTotalInterest(double totalPayment, double principal) {
    return totalPayment - principal;
}

void mortgageDetails(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double totalPayment = calculateTotalPayment(monthlyPayment, years);
    double totalInterest = calculateTotalInterest(totalPayment, principal);

    printf("\n--- Mortgage Details ---\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Duration: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

int main() {
    displayIntro();

    double principal = 0.0;
    double annualInterestRate = 0.0;
    int years = 0;

    printf("Enter the principal amount (in dollars): ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    printf("Enter the loan duration (in years): ");
    scanf("%d", &years);

    // Validate input
    if (principal <= 0 || annualInterestRate < 0 || years <= 0) {
        printf("Your input appears suspect, kindly review your figures.\n");
        return 1;
    }

    mortgageDetails(principal, annualInterestRate, years);
    displayFooter();

    return 0;
}