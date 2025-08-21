//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Function to calculate compound interest
double compoundInterest(double principal, double rate, int time) {
    return principal * pow(1 + rate/100, time);
}

// Function to calculate monthly payment for a loan
double monthlyPayment(double principal, double rate, int time) {
    return (principal * rate) / (1 - pow(1 + rate/100, -time));
}

// Function to calculate monthly savings for a goal
double monthlySavings(double goal, double rate, int time) {
    return (goal * rate * time) / (12 * (1 - pow(1 + rate/100, -time)));
}

int main() {
    double principal, rate, time;
    int choice;

    // Get user input for loan or savings
    printf("Welcome to the Personal Finance Planner!\n");
    printf("Enter 1 for loan calculations or 2 for savings calculations: ");
    scanf("%d", &choice);

    // Loan calculations
    if (choice == 1) {
        printf("Enter the principal amount: ");
        scanf("%lf", &principal);

        printf("Enter the interest rate: ");
        scanf("%lf", &rate);

        printf("Enter the loan term in months: ");
        scanf("%d", &time);

        printf("Your monthly payment will be $%.2lf\n", monthlyPayment(principal, rate, time));
        printf("The total interest paid will be $%.2lf\n", compoundInterest(principal, rate, time) - principal);
    }
    // Savings calculations
    else if (choice == 2) {
        printf("Enter the savings goal: ");
        scanf("%lf", &principal);

        printf("Enter the interest rate: ");
        scanf("%lf", &rate);

        printf("Enter the time frame in months: ");
        scanf("%d", &time);

        printf("To reach your goal, you need to save $%.2lf per month.\n", monthlySavings(principal, rate, time));
    }
    else {
        printf("Invalid choice.\n");
    }

    return 0;
}