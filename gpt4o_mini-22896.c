//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Ada Lovelace
#include <stdio.h>
#include <math.h>

// Function prototypes
void displayWelcomeMessage();
double calculateMonthlyPayment(double principal, double annualRate, int years);
void displayResults(double monthlyPayment, double totalPayment, double totalInterest, int years);

int main() {
    displayWelcomeMessage();
    
    double principal, annualRate;
    int years;

    // User input for mortgage details
    printf("Enter the loan amount (Principal): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in %%): ");
    scanf("%lf", &annualRate);
    
    printf("Enter the term of the loan in years: ");
    scanf("%d", &years);
    
    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    // Calculate total payment and total interest
    double totalPayment = monthlyPayment * years * 12;
    double totalInterest = totalPayment - principal;

    // Display results
    displayResults(monthlyPayment, totalPayment, totalInterest, years);

    return 0;
}

// Function to display a welcome message
void displayWelcomeMessage() {
    printf("---------------------------------------------------\n");
    printf("                Mortgage Calculator                 \n");
    printf("---------------------------------------------------\n");
}

// Function to calculate the monthly payment using the formula
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = (annualRate / 100) / 12;
    int numberOfPayments = years * 12;
    
    double monthlyPayment;

    if (annualRate == 0) {
        // In case of a zero interest rate
        monthlyPayment = principal / numberOfPayments;
    } else {
        monthlyPayment = principal * (monthlyRate * pow(1 + monthlyRate, numberOfPayments)) /
                         (pow(1 + monthlyRate, numberOfPayments) - 1);
    }

    return monthlyPayment;
}

// Function to display the results of the calculations
void displayResults(double monthlyPayment, double totalPayment, double totalInterest, int years) {
    printf("---------------------------------------------------\n");
    printf("                 Payment Summary                    \n");
    printf("---------------------------------------------------\n");
    printf("Loan Amount (Principal): $%.2f\n", totalPayment / (years * 12) * years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over the term of %d years: $%.2f\n", years, totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("---------------------------------------------------\n");
}