//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: curious
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMortgage(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int totalPayments = years * 12;
    double denominator = pow(1 + monthlyInterestRate, totalPayments) - 1;
    double monthlyPayment = (principal * monthlyInterestRate * pow(1 + monthlyInterestRate, totalPayments)) / denominator;
    return monthlyPayment;
}

// Function to display a friendly message
void displayGreetings() {
    printf("Welcome to the Curious Mortgage Calculator!\n");
    printf("Let’s dive into the wonderful world of mortgage calculations!\n\n");
}

// Function to get user input for mortgage details
void getMortgageDetails(double* principal, double* interestRate, int* years) {
    printf("Please enter the total loan amount (principal): ");
    scanf("%lf", principal);
    printf("Now, enter the annual interest rate (percentage): ");
    scanf("%lf", interestRate);
    printf("Lastly, enter the number of years for the mortgage: ");
    scanf("%d", years);
}

// Function to print the mortgage results
void printResults(double principal, double monthlyPayment) {
    printf("\nHere are the fascinating results:\n");
    printf("With a principal amount of: $%.2f\n", principal);
    printf("Your calculated monthly mortgage payment is: $%.2f\n", monthlyPayment);
    printf("Be sure to savor every moment of your mortgage journey!\n");
}

// Main function
int main() {
    double principal;
    double annualInterestRate;
    int years;

    // Greet the user in a spectacular manner
    displayGreetings();

    // Retrieve mortgage specifics from user
    getMortgageDetails(&principal, &annualInterestRate, &years);

    // Calculate the monthly mortgage payment
    double monthlyPayment = calculateMortgage(principal, annualInterestRate, years);

    // Present the results with flair
    printResults(principal, monthlyPayment);

    // Small farewell note
    printf("\nThank you for using the Curious Mortgage Calculator!\n");
    printf("May your finances ever be in your favor!\n");

    return 0;
}