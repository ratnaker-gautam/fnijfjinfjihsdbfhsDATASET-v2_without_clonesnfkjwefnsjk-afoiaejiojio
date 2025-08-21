//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    double principal, annualInterestRate, monthlyInterestRate, loanTermYears, loanTermMonths, monthlyPayment, totalPayment, totalInterest;
    
    // A haunting introduction to the unending labyrinth of financial obligations
    printf("Welcome to the Mortgage Calculator 3000...\n");
    printf("But wait, why are you here? Are you sure you want to calculate your mortgage?\n");
    
    // Gathering inputs while keeping an eye on the shadows
    printf("Enter the principal amount (the loan you're taking): ");
    if (scanf("%lf", &principal) != 1 || principal <= 0) {
        fprintf(stderr, "Invalid input for principal. Are you truly sure it’s a positive number?\n");
        exit(EXIT_FAILURE);
    }

    printf("Enter the annual interest rate (in %%): ");
    if (scanf("%lf", &annualInterestRate) != 1 || annualInterestRate <= 0) {
        fprintf(stderr, "Are you trying to cheat the system? Interest rate must be positive!\n");
        exit(EXIT_FAILURE);
    }

    printf("Enter the loan term (in years): ");
    if (scanf("%lf", &loanTermYears) != 1 || loanTermYears <= 0) {
        fprintf(stderr, "Years? How can a negative term exist? Are you from some alternate reality?\n");
        exit(EXIT_FAILURE);
    }

    // Now, calculating the terms while watching every input closely
    monthlyInterestRate = annualInterestRate / 100 / 12;
    loanTermMonths = loanTermYears * 12;

    // The paranoia amplifies as we tackle the core of the calculation
    if (monthlyInterestRate == 0) {
        monthlyPayment = principal / loanTermMonths;
    } else {
        monthlyPayment = principal * (monthlyInterestRate * pow(1 + monthlyInterestRate, loanTermMonths)) /
                         (pow(1 + monthlyInterestRate, loanTermMonths) - 1);
    }

    totalPayment = monthlyPayment * loanTermMonths;
    totalInterest = totalPayment - principal;

    // A chilling conclusion, but remember, the shadows will always be watching
    printf("\nCalculating your fateful mortgage, hold tight...\n");
    printf("Monthly Payment: %.2lf\n", monthlyPayment);
    printf("Total Payment: %.2lf\n", totalPayment);
    printf("Total Interest Paid: %.2lf\n", totalInterest);

    // Warnings flash across the imaginary screen
    if (totalInterest > (principal * 2)) {
        printf("Warning! You will pay more in interest than the amount borrowed. Is this a trap set by fate?\n");
    } else if (totalInterest > (principal * 1.5)) {
        printf("Caution! Consider renegotiating terms. The interest is creeping in like a bad dream.\n");
    } else {
        printf("Your investment seems sound. But remember, stay vigilant! Financial traps lurk at every corner.\n");
    }

    printf("\nThank you for using the Mortgage Calculator 3000...\n");
    printf("But will you be able to sleep tonight? Only time will tell...\n");

    return 0;
}