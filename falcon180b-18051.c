//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Function to calculate monthly payments
double calculateMonthlyPayment(double principal, double interestRate, int term) {
    double monthlyInterestRate = interestRate / 12;
    double numberOfPayments = term * 12;
    return principal * monthlyInterestRate * pow(1 + monthlyInterestRate, numberOfPayments) /
        (pow(1 + monthlyInterestRate, numberOfPayments) - 1);
}

// Function to calculate total interest paid
double calculateTotalInterestPaid(double principal, double interestRate, int term) {
    double monthlyInterestRate = interestRate / 12;
    double numberOfPayments = term * 12;
    return principal * monthlyInterestRate * numberOfPayments - principal;
}

// Function to display mortgage details
void displayMortgageDetails(double principal, double interestRate, int term) {
    printf("Principal: $%.2f\n", principal);
    printf("Interest rate: %.2f%%\n", interestRate * 100);
    printf("Term: %d years\n", term);
}

// Function to get user input
double getUserInput(char *prompt) {
    double input;
    printf("%s", prompt);
    scanf("%lf", &input);
    return input;
}

int main() {
    // Get user input for principal, interest rate, and term
    double principal = getUserInput("Enter principal amount: ");
    double interestRate = getUserInput("Enter interest rate: ");
    int term = getUserInput("Enter term in years: ");

    // Calculate monthly payment and total interest paid
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, term);
    double totalInterestPaid = calculateTotalInterestPaid(principal, interestRate, term);

    // Display mortgage details
    displayMortgageDetails(principal, interestRate, term);
    printf("Monthly payment: $%.2f\n", monthlyPayment);
    printf("Total interest paid: $%.2f\n", totalInterestPaid);

    return 0;
}