//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

// function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interest, int years) {
    double monthlyInterest = interest / 1200;
    int months = years * 12;
    double payment = (principal * monthlyInterest) / (1 - pow(1 + monthlyInterest, -months));
    return payment;
}

// function to calculate total interest paid
double calculateTotalInterest(double principal, double interest, int years) {
    double monthlyInterest = interest / 1200;
    int months = years * 12;
    double payment = (principal * monthlyInterest) / (1 - pow(1 + monthlyInterest, -months));
    double totalInterest = (payment * months) - principal;
    return totalInterest;
}

int main() {
    double principal, interest, years;
    int choice;
    char input[10];

    // get input from user
    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &interest);

    printf("Enter number of years: ");
    scanf("%d", &years);

    printf("Enter your choice:\n1. Calculate Monthly Payment\n2. Calculate Total Interest\n");
    scanf("%s", input);

    // call appropriate function based on user's choice
    switch(choice) {
        case 1:
            printf("Monthly Payment: $%.2f\n", calculateMonthlyPayment(principal, interest, years));
            break;
        case 2:
            printf("Total Interest: $%.2f\n", calculateTotalInterest(principal, interest, years));
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}