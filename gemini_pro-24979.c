//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: lively
#include <stdio.h>
#include <stdbool.h>

// A dramatic pause for effect
void dramaticPause() {
    printf("\n\n*Dramatic pause*\n");
}

// Calculate the monthly payment for a mortgage
double calculateMonthlyPayment(double principal, double annualInterestRate, int loanTermInYears) {
    double monthlyInterestRate = annualInterestRate / 12;
    double loanTermInMonths = loanTermInYears * 12;
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -loanTermInMonths));
    return monthlyPayment;
}

// The main function where the magic happens
int main() {
    // Declare the variables we'll need
    double principal, annualInterestRate, loanTermInYears, monthlyPayment;
    bool doAnotherCalculation = true;

    // Let's welcome our user with some flair
    printf("\n**Welcome to the Mortgage Calculator Extravaganza!**\n");
    printf("Are you ready to discover the secrets of homeownership?\n");

    // Loop until the user is ready to bid us adieu
    while (doAnotherCalculation) {

        // Gather the user's input
        printf("\nLet's crunch some numbers!\n");
        printf("What is the principal amount of your loan? ");
        scanf("%lf", &principal);

        printf("What is the annual interest rate (as a percentage)? ");
        scanf("%lf", &annualInterestRate);

        printf("How many years is your loan term? ");
        scanf("%d", &loanTermInYears);

        // Calculate the monthly payment
        monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, loanTermInYears);

        // Reveal the grand total with a flourish!
        printf("\n**Drumroll, please...**\n");
        printf("Your monthly mortgage payment is: $%.2f\n", monthlyPayment);
        dramaticPause();

        // Ask the user if they want to do another calculation
        printf("Would you like to calculate another mortgage (y/n)? ");
        char answer;
        scanf(" %c", &answer);
        doAnotherCalculation = (answer == 'y');
    }

    // Bid farewell to our user
    printf("\n**Thank you for using the Mortgage Calculator Extravaganza!**\n");
    printf("May your homeownership journey be filled with joy and affordability.\n");

    return 0;
}