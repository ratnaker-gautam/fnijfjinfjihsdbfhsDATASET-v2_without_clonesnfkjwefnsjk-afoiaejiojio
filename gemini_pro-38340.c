//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define MONTHS_PER_YEAR 12

// Function Prototypes
double calculateMortgagePayment(double principal, double interestRate, int term);
void printMortgageSchedule(double principal, double interestRate, int term);

// Main Function
int main() {
    // Declare variables
    double principal;
    double interestRate;
    int term;

    // Get user input
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &interestRate);

    printf("Enter the loan term (in years): ");
    scanf("%d", &term);

    // Calculate the mortgage payment
    double payment = calculateMortgagePayment(principal, interestRate, term);

    // Print the mortgage payment
    printf("The monthly mortgage payment is: $%.2f\n", payment);

    // Print the mortgage schedule
    printMortgageSchedule(principal, interestRate, term);

    return 0;
}

// Function to calculate the mortgage payment
double calculateMortgagePayment(double principal, double interestRate, int term) {
    // Convert the interest rate to a monthly rate
    double monthlyInterestRate = interestRate / MONTHS_PER_YEAR / 100;

    // Calculate the number of months in the loan term
    int numMonths = term * MONTHS_PER_YEAR;

    // Calculate the monthly payment
    double payment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numMonths));

    return payment;
}

// Function to print the mortgage schedule
void printMortgageSchedule(double principal, double interestRate, int term) {
    // Convert the interest rate to a monthly rate
    double monthlyInterestRate = interestRate / MONTHS_PER_YEAR / 100;

    // Calculate the number of months in the loan term
    int numMonths = term * MONTHS_PER_YEAR;

    // Print the header row
    printf("%-10s %-10s %-10s %-10s\n", "Month", "Payment", "Principal", "Interest");

    // Print the schedule for each month
    for (int i = 1; i <= numMonths; i++) {
        // Calculate the payment, principal, and interest for the month
        double payment = calculateMortgagePayment(principal, interestRate, term);
        double principalPaid = payment - (principal * monthlyInterestRate);
        double interestPaid = payment - principalPaid;

        // Update the principal balance
        principal -= principalPaid;

        // Print the schedule for the month
        printf("%-10d %-10.2f %-10.2f %-10.2f\n", i, payment, principalPaid, interestPaid);
    }
}