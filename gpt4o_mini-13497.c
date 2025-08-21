//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: curious
#include <stdio.h>
#include <math.h>

// Function prototype
void displayWelcomeMessage();
void calculateMortgage(double principal, double annualInterestRate, int years);
void getInput(double *principal, double *annualInterestRate, int *years);
void displayMortgageDetails(double principal, double monthlyPayment, double totalPayment, double totalInterest);

int main() {
    displayWelcomeMessage();

    double principal;
    double annualInterestRate;
    int years;
    
    getInput(&principal, &annualInterestRate, &years);
    calculateMortgage(principal, annualInterestRate, years);

    return 0;
}

// Function to display a welcome message
void displayWelcomeMessage() {
    printf("**********************************************\n");
    printf("*               Mortgage Calculator          *\n");
    printf("**********************************************\n");
    printf("Welcome to the whimsical world of Mortgage!\n");
    printf("Let's embark on a financial journey where numbers dance and dreams are built!\n");
}

// Function to gather user input
void getInput(double *principal, double *annualInterestRate, int *years) {
    printf("Please enter the principal loan amount (in dollars): ");
    scanf("%lf", principal);
    
    printf("Now, kindly provide the annual interest rate (as a percentage): ");
    scanf("%lf", annualInterestRate);
    
    printf("Lastly, let us know the duration of the mortgage (in years): ");
    scanf("%d", years);
}

// Function to calculate and display the mortgage details
void calculateMortgage(double principal, double annualInterestRate, int years) {
    // Convert annual interest rate to a monthly interest rate
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    
    // Total number of payments (months)
    int totalPayments = years * 12;

    // Calculate monthly payment using formula
    double monthlyPayment = (principal * monthlyInterestRate) /
                            (1 - pow(1 + monthlyInterestRate, -totalPayments));
    
    // Calculate total payment and total interest
    double totalPayment = monthlyPayment * totalPayments;
    double totalInterest = totalPayment - principal;
    
    // Display the details elegantly
    displayMortgageDetails(principal, monthlyPayment, totalPayment, totalInterest);
}

// Function to print the detailed mortgage information
void displayMortgageDetails(double principal, double monthlyPayment, double totalPayment, double totalInterest) {
    printf("\nHere's the magical summary of your mortgage:\n");
    printf("------------------------------------------------\n");
    printf("Principal Loan Amount:          $%.2f\n", principal);
    printf("Monthly Payment:                $%.2f\n", monthlyPayment);
    printf("Total Payments Over Time:       $%.2f\n", totalPayment);
    printf("Total Interest Paid:            $%.2f\n", totalInterest);
    printf("------------------------------------------------\n");
    printf("Thank you for trusting the numbers. May your mortgage journey be prosperous!\n");
}