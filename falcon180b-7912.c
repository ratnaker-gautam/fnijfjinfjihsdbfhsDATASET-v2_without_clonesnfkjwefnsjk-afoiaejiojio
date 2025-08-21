//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: recursive
#include <stdio.h>

#define PI 3.1415926535897932384626

// Function to calculate the monthly payment for a mortgage
double calculateMonthlyPayment(double principal, double interestRate, int termInMonths) {
    return (principal * (interestRate / 1200.0)) / (1 - pow((1 + (interestRate / 1200.0)), -termInMonths));
}

// Function to calculate the total interest paid over the term of the mortgage
double calculateTotalInterest(double principal, double interestRate, int termInMonths) {
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, termInMonths);
    double totalInterest = (monthlyPayment * termInMonths) - principal;
    return totalInterest;
}

// Function to calculate the total cost of the mortgage
double calculateTotalCost(double principal, double interestRate, int termInMonths) {
    double totalInterest = calculateTotalInterest(principal, interestRate, termInMonths);
    double totalCost = principal + totalInterest;
    return totalCost;
}

// Function to calculate the amortization schedule for a mortgage
void calculateAmortizationSchedule(double principal, double interestRate, int termInMonths) {
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, termInMonths);
    double totalInterest = calculateTotalInterest(principal, interestRate, termInMonths);
    double totalCost = calculateTotalCost(principal, interestRate, termInMonths);

    printf("Amortization Schedule:\n");
    printf("Principal: $%.2f\n", principal);
    printf("Interest Rate: %.2f%%\n", interestRate * 100);
    printf("Term: %d months\n", termInMonths);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Interest: $%.2f\n", totalInterest);
    printf("Total Cost: $%.2f\n", totalCost);

    printf("\n");
    printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");
    printf("----------------------------------------------------\n");
    for (int i = 1; i <= termInMonths; i++) {
        double balance = principal - (monthlyPayment * i);
        double interest = monthlyPayment - (balance / (termInMonths - i + 1));
        double principalPayment = monthlyPayment - interest;
        printf("%d\t$%.2f\t$%.2f\t$%.2f\t$%.2f\n", i, monthlyPayment, interest, principalPayment, balance);
    }
}

int main() {
    double principal;
    double interestRate;
    int termInMonths;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &interestRate);

    printf("Enter the term of the mortgage (in months): ");
    scanf("%d", &termInMonths);

    calculateAmortizationSchedule(principal, interestRate, termInMonths);

    return 0;
}