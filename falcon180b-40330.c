//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: introspective
#include<stdio.h>
#include<math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double loanAmount, double interestRate, int loanYears)
{
    double monthlyRate = (interestRate / 1200);
    double monthlyPayment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -loanYears * 12));
    return monthlyPayment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double loanAmount, double interestRate, int loanYears)
{
    double monthlyRate = (interestRate / 1200);
    double monthlyPayment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -loanYears * 12));
    double totalInterest = (monthlyPayment * loanYears * 12) - loanAmount;
    return totalInterest;
}

// Function to print mortgage details
void printMortgageDetails(double loanAmount, double interestRate, int loanYears, double monthlyPayment, double totalInterest)
{
    printf("Loan Amount: $%.2f\n", loanAmount);
    printf("Interest Rate: %.2f%%\n", interestRate * 100);
    printf("Loan Years: %d\n", loanYears);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

int main()
{
    double loanAmount, interestRate, monthlyPayment, totalInterest;
    int loanYears;

    // Get user input
    printf("Enter Loan Amount: $");
    scanf("%lf", &loanAmount);
    printf("Enter Interest Rate: ");
    scanf("%lf", &interestRate);
    printf("Enter Loan Years: ");
    scanf("%d", &loanYears);

    // Calculate monthly payment and total interest
    monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, loanYears);
    totalInterest = calculateTotalInterest(loanAmount, interestRate, loanYears);

    // Print mortgage details
    printf("\nMortgage Details:\n");
    printMortgageDetails(loanAmount, interestRate, loanYears, monthlyPayment, totalInterest);

    return 0;
}