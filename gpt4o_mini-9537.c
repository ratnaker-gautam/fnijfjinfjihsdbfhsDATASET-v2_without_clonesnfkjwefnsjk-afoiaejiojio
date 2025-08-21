//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>

// Function prototypes
void inputDetails(double* principal, double* annualInterestRate, int* years);
double calculateMonthlyPayment(double principal, double monthlyInterestRate, int months);
void displayResult(double monthlyPayment, double totalPayment, double totalInterest);

int main() {
    // Variable declaration
    double principal;
    double annualInterestRate;
    int years;
    double monthlyPayment, totalPayment, totalInterest;
    int months;
    
    // Input the mortgage details
    inputDetails(&principal, &annualInterestRate, &years);
    
    // Convert annual interest rate to monthly and total months
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    months = years * 12;
    
    // Calculate monthly payment
    if (monthlyInterestRate > 0) {
        monthlyPayment = calculateMonthlyPayment(principal, monthlyInterestRate, months);
    } else {
        monthlyPayment = principal / months; // For zero interest case
    }

    // Calculate total payment and total interest
    totalPayment = monthlyPayment * months;
    totalInterest = totalPayment - principal;

    // Display the results
    displayResult(monthlyPayment, totalPayment, totalInterest);

    return 0; // End of program
}

// Function to input mortgage details
void inputDetails(double* principal, double* annualInterestRate, int* years) {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("====================================\n");
    printf("Enter the principal amount (loan amount): ");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);
    printf("Enter the number of years for the mortgage: ");
    scanf("%d", years);
    printf("Thanks for providing your details!\n");
}

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double monthlyInterestRate, int months) {
    double numerator = principal * monthlyInterestRate * pow(1 + monthlyInterestRate, months);
    double denominator = pow(1 + monthlyInterestRate, months) - 1;
    return numerator / denominator;
}

// Function to display the results
void displayResult(double monthlyPayment, double totalPayment, double totalInterest) {
    printf("\nMortgage Payment Summary:\n");
    printf("==========================\n");
    printf("Monthly Payment: $%.2lf\n", monthlyPayment);
    printf("Total Payment over the term: $%.2lf\n", totalPayment);
    printf("Total Interest Paid: $%.2lf\n", totalInterest);
    printf("Thank you for using the Mortgage Calculator!\n");
}