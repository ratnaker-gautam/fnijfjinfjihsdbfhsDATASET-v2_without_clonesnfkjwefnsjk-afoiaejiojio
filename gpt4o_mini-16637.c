//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void dreamOfMortgages(double principal, double annualRate, int loanTermYears) {
    double monthlyRate = (annualRate / 100) / 12;
    int totalPayments = loanTermYears * 12;

    double monthlyPayment = principal * 
                             (monthlyRate * pow(1 + monthlyRate, totalPayments)) / 
                             (pow(1 + monthlyRate, totalPayments) - 1);

    printf("In the land of paper currency, where dreams float like clouds,\n");
    printf("The monthly payment exists: $%.2f\n", monthlyPayment);
    printf("This number spins in the air, tangled in desire and hope.\n");
}

double exploreYearlyInterest(double principal, double annualRate) {
    double interest = principal * (annualRate / 100);
    printf("The annual interest, like a golden fish, swims in the sea of finance: $%.2f\n", interest);
    return interest;
}

void visualizePayments(int totalPayments, double monthlyPayment) {
    printf("\nEach payment, a tiny step on the staircase of debt:\n");
    for (int i = 1; i <= totalPayments; i++) {
        printf("Month %d: $%.2f ", i, monthlyPayment);
        if (i % 12 == 0) 
            printf("(Year %d)\n", i / 12);
        else 
            printf("\n");
    }
}

void converseWithTheUser() {
    double principal;
    double annualRate;
    int loanTermYears;

    printf("Tell me, dear traveler, what is the value of your dream house? (Principal Amount): ");
    scanf("%lf", &principal);
    
    printf("What kind of annual magic (interest rate) do you wish to invoke? (in percentage): ");
    scanf("%lf", &annualRate);
    
    printf("For how many journeys around the sun will you pay? (Loan Term in Years): ");
    scanf("%d", &loanTermYears);

    printf("\nYou have invoked the mystical properties of the loan.\n");
    dreamOfMortgages(principal, annualRate, loanTermYears);
    double yearlyInterest = exploreYearlyInterest(principal, annualRate);
    printf("Your yearly interest is a whisper in the wind: $%.2f\n", yearlyInterest);
    
    visualizePayments(loanTermYears * 12, yearlyInterest + (principal / loanTermYears));
}

int main() {
    printf("Welcome to the Mortgage Calculator – a journey into surrealistic finance!\n");
    converseWithTheUser();
    printf("May your house echo with dreams and your payments be gentle like the breeze.\n");
    
    return 0;
}