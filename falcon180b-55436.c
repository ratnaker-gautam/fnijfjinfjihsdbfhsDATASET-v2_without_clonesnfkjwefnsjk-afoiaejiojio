//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: visionary
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Mortgage Calculator Function Prototypes
double calculateMonthlyPayment(double principal, double rate, int term);
double calculateTotalPayment(double monthlyPayment, int term);
double calculateTotalInterest(double monthlyPayment, double principal, int term);

int main() {
    double principal, rate, monthlyPayment, totalPayment, totalInterest;
    int term;

    // Prompt user for input
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (in percentage): ");
    scanf("%lf", &rate);

    printf("Enter the term (in months): ");
    scanf("%d", &term);

    // Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, rate, term);

    // Calculate total payment
    totalPayment = calculateTotalPayment(monthlyPayment, term);

    // Calculate total interest
    totalInterest = calculateTotalInterest(monthlyPayment, principal, term);

    // Display results
    printf("Monthly Payment: $%.2lf\n", monthlyPayment);
    printf("Total Payment: $%.2lf\n", totalPayment);
    printf("Total Interest: $%.2lf\n", totalInterest);

    return 0;
}

// Calculates the monthly payment based on the principal, rate, and term
double calculateMonthlyPayment(double principal, double rate, int term) {
    double monthlyRate, monthlyPayment;

    // Convert annual rate to monthly rate
    monthlyRate = rate / 12;

    // Calculate monthly payment
    monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -term));

    return monthlyPayment;
}

// Calculates the total payment based on the monthly payment and term
double calculateTotalPayment(double monthlyPayment, int term) {
    double totalPayment;

    // Calculate total payment
    totalPayment = monthlyPayment * term;

    return totalPayment;
}

// Calculates the total interest based on the monthly payment, principal, and term
double calculateTotalInterest(double monthlyPayment, double principal, int term) {
    double totalPayment, totalInterest;

    // Calculate total payment
    totalPayment = monthlyPayment * term;

    // Calculate total interest
    totalInterest = totalPayment - principal;

    return totalInterest;
}