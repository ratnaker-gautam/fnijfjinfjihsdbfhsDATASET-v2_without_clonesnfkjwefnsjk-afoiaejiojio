//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Let's get some information from the user!

    // How much do you want to borrow?
    printf("How much do you want to borrow? ");
    double loanAmount;
    scanf("%lf", &loanAmount);
    // Make sure the user entered a positive number
    if (loanAmount <= 0) {
        printf("Invalid input. Please enter a positive number.\n");
        return 1;
    }

    // What's the annual interest rate?
    printf("What's the annual interest rate (as a percentage)? ");
    double interestRate;
    scanf("%lf", &interestRate);
    // Make sure the user entered a positive number
    if (interestRate <= 0) {
        printf("Invalid input. Please enter a positive number.\n");
        return 1;
    }

    // How many years will the loan be for?
    printf("How many years will the loan be for? ");
    int loanTerm;
    scanf("%d", &loanTerm);
    // Make sure the user entered a positive number
    if (loanTerm <= 0) {
        printf("Invalid input. Please enter a positive number.\n");
        return 1;
    }

    // Now let's do some math!

    // First, we need to convert the annual interest rate to a monthly rate
    double monthlyInterestRate = interestRate / 100.0 / 12.0;

    // Next, we need to calculate the number of payments
    int numPayments = loanTerm * 12;

    // Now we can calculate the monthly payment using the formula:
    // P = L * (c * (1 + c)^n) / ((1 + c)^n - 1)
    // where:
    // P is the monthly payment
    // L is the loan amount
    // c is the monthly interest rate
    // n is the number of payments
    double monthlyPayment = loanAmount * (monthlyInterestRate * pow(1 + monthlyInterestRate, numPayments)) / (pow(1 + monthlyInterestRate, numPayments) - 1);

    // Finally, let's show the user the results

    printf("Your monthly payment will be $%.2f.\n", monthlyPayment);
    printf("The total interest you will pay over the life of the loan is $%.2f.\n", monthlyPayment * numPayments - loanAmount);

    return 0;
}