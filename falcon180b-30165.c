//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int main() {
    int choice;
    double loanAmount, interestRate, years, monthlyPayment, totalInterest, monthlyInterest;

    printf("Welcome to the Mortgage Calculator\n");
    printf("Please choose an option:\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Calculate Total Interest\n");
    printf("3. Exit\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter the loan amount: ");
            scanf("%lf", &loanAmount);
            printf("Enter the interest rate: ");
            scanf("%lf", &interestRate);
            printf("Enter the number of years: ");
            scanf("%lf", &years);

            monthlyPayment = (loanAmount * interestRate) / (1 - pow(1 + interestRate, -years * 12));

            printf("Monthly Payment: $%.2lf\n", monthlyPayment);
            break;

        case 2:
            printf("Enter the loan amount: ");
            scanf("%lf", &loanAmount);
            printf("Enter the interest rate: ");
            scanf("%lf", &interestRate);
            printf("Enter the number of years: ");
            scanf("%lf", &years);

            totalInterest = (loanAmount * interestRate * years) / (1 - pow(1 + interestRate, -years * 12));

            printf("Total Interest: $%.2lf\n", totalInterest);
            break;

        case 3:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}