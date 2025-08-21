//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: intelligent
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int numOfMonths) {
    double monthlyInterestRate = interestRate / 12;
    double monthlyPayment = principal * monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -numOfMonths));
    return monthlyPayment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double principal, double interestRate, int numOfMonths) {
    double monthlyInterestRate = interestRate / 12;
    double totalInterest = principal * numOfMonths * monthlyInterestRate;
    return totalInterest;
}

// Function to calculate total cost of mortgage
double calculateTotalCost(double principal, double interestRate, int numOfMonths) {
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, numOfMonths);
    double totalInterest = calculateTotalInterest(principal, interestRate, numOfMonths);
    double totalCost = principal + totalInterest;
    return totalCost;
}

int main() {
    double principal, interestRate, numOfMonths;

    // Get input from user
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &interestRate);

    printf("Enter the number of months: ");
    scanf("%d", &numOfMonths);

    // Calculate monthly payment, total interest, and total cost
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, numOfMonths);
    double totalInterest = calculateTotalInterest(principal, interestRate, numOfMonths);
    double totalCost = calculateTotalCost(principal, interestRate, numOfMonths);

    // Print results
    printf("\nMonthly Payment: $%.2lf\n", monthlyPayment);
    printf("Total Interest: $%.2lf\n", totalInterest);
    printf("Total Cost: $%.2lf\n", totalCost);

    return 0;
}