//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: funny
#include <stdio.h>
#include <math.h>

void welcome() {
    printf("Welcome to the C Mortgage Calculator!\n");
    printf("Where we calculate mortgages faster than your dog can chase its tail!\n");
    printf("----------------------------------------------------------\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int months) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -months));
}

void getUserInput(double *principal, double *annualInterestRate, int *months) {
    printf("Ready to borrow big bucks? Enter your principal amount: ");
    scanf("%lf", principal);
    printf("What's the interest rate? (We promise not to tell your mom): ");
    scanf("%lf", annualInterestRate);
    printf("For how many months do you want to pay your mortgage? ");
    scanf("%d", months);
}

void displayResults(double principal, double annualInterestRate, int months, double monthlyPayment) {
    printf("\nCalculating… brace yourself!\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("Your principal amount should be: $%.2lf\n", principal);
    printf("With interest rate: %.2lf%%\n", annualInterestRate);
    printf("For a duration of: %d months\n", months);
    printf("Your monthly payment (which better be under your budget): $%.2lf\n", monthlyPayment);
    printf("Remember: every time you pay this, a poor coffee gets sacrificed!\n");
}

int main() {
    welcome();

    double principal;
    double annualInterestRate;
    int months;

    getUserInput(&principal, &annualInterestRate, &months);

    if (principal <= 0 || annualInterestRate < 0 || months <= 0) {
        printf("Oops! Looks like you entered something incorrectly.\n");
        printf("Try not to break the calculator next time, okay? 😜\n");
        return 1;
    }

    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, months);
    displayResults(principal, annualInterestRate, months, monthlyPayment);

    printf("Want to take your chances with another number? (y/n): ");
    char choice;
    scanf(" %c", &choice);
    
    while (choice == 'y' || choice == 'Y') {
        getUserInput(&principal, &annualInterestRate, &months);
        
        if (principal <= 0 || annualInterestRate < 0 || months <= 0) {
            printf("Oops! Looks like you entered something incorrectly again.\n");
            printf("Are you okay? 😅\n");
            break;
        }

        monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, months);
        displayResults(principal, annualInterestRate, months, monthlyPayment);
        
        printf("Want to take your chances with another number? (y/n): ");
        scanf(" %c", &choice);
    }

    printf("Thanks for playing with the C Mortgage Calculator! \n");
    printf("Remember, a mortgage may be scary, but it’s way less scary than skipping your coffee!\n");
    
    return 0;
}