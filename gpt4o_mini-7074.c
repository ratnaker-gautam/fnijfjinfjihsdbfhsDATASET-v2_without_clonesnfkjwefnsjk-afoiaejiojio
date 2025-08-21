//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: automated
#include <stdio.h>
#include <math.h>

// Function prototypes
void getMortgageDetails(double *principal, double *annualInterestRate, int *loanTerm);
double calculateMonthlyPayment(double principal, double monthlyInterestRate, int totalPayments);
void displayResults(double monthlyPayment, double totalPayment, double totalInterest);

int main() {
    // Variable declarations
    double principal;
    double annualInterestRate;
    int loanTerm;
    
    // Get mortgage details from the user
    getMortgageDetails(&principal, &annualInterestRate, &loanTerm);
    
    // Calculate monthly interest rate and total number of payments
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = loanTerm * 12;

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, monthlyInterestRate, totalPayments);
    
    // Calculate total payment and total interest
    double totalPayment = monthlyPayment * totalPayments;
    double totalInterest = totalPayment - principal;

    // Display results
    displayResults(monthlyPayment, totalPayment, totalInterest);
    
    return 0;
}

// Function to get mortgage details from the user
void getMortgageDetails(double *principal, double *annualInterestRate, int *loanTerm) {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount (principal): ");
    scanf("%lf", principal);
    
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);
    
    printf("Please enter the loan term (in years): ");
    scanf("%d", loanTerm);
    
    // Validate inputs
    if (*principal <= 0 || *annualInterestRate <= 0 || *loanTerm <= 0) {
        printf("Error: Please enter positive values for all fields.\n");
        exit(1);
    }
}

// Function to calculate the monthly payment
double calculateMonthlyPayment(double principal, double monthlyInterestRate, int totalPayments) {
    if (monthlyInterestRate == 0) {
        return principal / totalPayments; // Handle case for zero interest
    }
    
    double numerator = monthlyInterestRate * pow(1 + monthlyInterestRate, totalPayments);
    double denominator = pow(1 + monthlyInterestRate, totalPayments) - 1;
    return principal * (numerator / denominator);
}

// Function to display results
void displayResults(double monthlyPayment, double totalPayment, double totalInterest) {
    printf("\nMortgage Summary:\n");
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over the life of the loan: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("\nThank you for using the Mortgage Calculator!\n");
}