//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define the main function
int main() {
    // Declare variables
    double loanAmount, interestRate, term, monthlyPayment;
    char choice;

    // Initialize variables
    loanAmount = 0.0;
    interestRate = 0.0;
    term = 0.0;
    monthlyPayment = 0.0;

    // Display welcome message
    printf("Welcome to the Cyberpunk Mortgage Calculator!\n");

    // Get loan amount from user
    printf("Enter the loan amount: ");
    scanf("%lf", &loanAmount);

    // Get interest rate from user
    printf("Enter the interest rate (as a decimal): ");
    scanf("%lf", &interestRate);

    // Get loan term from user
    printf("Enter the loan term (in years): ");
    scanf("%lf", &term);

    // Calculate monthly payment
    monthlyPayment = (loanAmount * interestRate) / (1 - pow(1 + interestRate, -term));

    // Display monthly payment
    printf("Your monthly payment is: $%.2lf\n", monthlyPayment);

    // Ask user if they want to continue
    printf("Do you want to continue (Y/N)? ");
    scanf(" %c", &choice);

    // Continue loop
    while (choice == 'Y' || choice == 'y') {
        // Reset variables
        loanAmount = 0.0;
        interestRate = 0.0;
        term = 0.0;
        monthlyPayment = 0.0;

        // Get loan amount from user
        printf("Enter the loan amount: ");
        scanf("%lf", &loanAmount);

        // Get interest rate from user
        printf("Enter the interest rate (as a decimal): ");
        scanf("%lf", &interestRate);

        // Get loan term from user
        printf("Enter the loan term (in years): ");
        scanf("%lf", &term);

        // Calculate monthly payment
        monthlyPayment = (loanAmount * interestRate) / (1 - pow(1 + interestRate, -term));

        // Display monthly payment
        printf("Your monthly payment is: $%.2lf\n", monthlyPayment);

        // Ask user if they want to continue
        printf("Do you want to continue (Y/N)? ");
        scanf(" %c", &choice);
    }

    // Exit program
    return 0;
}