//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the compound interest
double compoundInterest(double principal, double rate, int time) {
    return principal * pow(1 + rate/100, time);
}

// Function to calculate the simple interest
double simpleInterest(double principal, double rate, int time) {
    return (principal * rate * time) / 100;
}

// Function to calculate the monthly payment for a loan
double monthlyPayment(double principal, double rate, int time) {
    return (principal * rate * (1 + rate/12)) / ((1 - pow(1 + rate/12, -time)) / rate);
}

int main() {
    double principal, rate, time;
    char choice;

    do {
        printf("\nWelcome to the Personal Finance Planner!\n");
        printf("Please choose an option:\n");
        printf("1. Calculate Compound Interest\n");
        printf("2. Calculate Simple Interest\n");
        printf("3. Calculate Monthly Payment for a Loan\n");
        printf("4. Exit\n");

        scanf("%c", &choice);

        switch(choice) {
            case '1':
                printf("Enter the principal amount: ");
                scanf("%lf", &principal);
                printf("Enter the annual interest rate (in percentage): ");
                scanf("%lf", &rate);
                printf("Enter the time period (in years): ");
                scanf("%d", &time);
                printf("The compound interest is: $%.2lf\n", compoundInterest(principal, rate, time));
                break;

            case '2':
                printf("Enter the principal amount: ");
                scanf("%lf", &principal);
                printf("Enter the annual interest rate (in percentage): ");
                scanf("%lf", &rate);
                printf("Enter the time period (in years): ");
                scanf("%d", &time);
                printf("The simple interest is: $%.2lf\n", simpleInterest(principal, rate, time));
                break;

            case '3':
                printf("Enter the principal amount: ");
                scanf("%lf", &principal);
                printf("Enter the annual interest rate (in percentage): ");
                scanf("%lf", &rate);
                printf("Enter the time period (in years): ");
                scanf("%d", &time);
                printf("The monthly payment for the loan is: $%.2lf\n", monthlyPayment(principal, rate, time));
                break;

            case '4':
                printf("Thank you for using the Personal Finance Planner!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while(choice!= '4');

    return 0;
}