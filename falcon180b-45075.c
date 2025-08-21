//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: intelligent
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int numberOfMonths) {
    double payment = (principal * interestRate) / (1 - pow(1 + interestRate, -numberOfMonths));
    return payment;
}

// Function to calculate total interest
double calculateTotalInterest(double principal, double interestRate, int numberOfMonths) {
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, numberOfMonths);
    double totalInterest = (monthlyPayment * numberOfMonths) - principal;
    return totalInterest;
}

// Function to calculate amortization schedule
void calculateAmortizationSchedule(double principal, double interestRate, int numberOfMonths) {
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, numberOfMonths);
    double totalInterest = calculateTotalInterest(principal, interestRate, numberOfMonths);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Interest: $%.2f\n", totalInterest);
    printf("Amortization Schedule:\n");
    printf("Month\tPayment\tPrincipal\tInterest\tBalance\n");
    for (int i = 1; i <= numberOfMonths; i++) {
        double principalPayment = monthlyPayment - (monthlyPayment * interestRate);
        double newBalance = principal - principalPayment;
        printf("%d\t\t$%.2f\t\t$%.2f\t\t$%.2f\t\t$%.2f\n", i, monthlyPayment, principalPayment, monthlyPayment * interestRate, newBalance);
    }
}

int main() {
    double principal;
    double interestRate;
    int numberOfMonths;

    // Get user input
    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate (as a decimal): ");
    scanf("%lf", &interestRate);

    printf("Enter number of months: ");
    scanf("%d", &numberOfMonths);

    // Calculate and display results
    calculateAmortizationSchedule(principal, interestRate, numberOfMonths);

    return 0;
}