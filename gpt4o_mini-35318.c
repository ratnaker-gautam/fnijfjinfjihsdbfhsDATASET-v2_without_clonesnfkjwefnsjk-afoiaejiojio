//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: curious
#include <stdio.h>
#include <math.h>

// Function declarations
double calculateMonthlyPayment(double principal, double annualInterestRate, int years);
void displayResults(double monthlyPayment, double totalPayment, double totalInterest);
void calculateAmortizationSchedule(double principal, double annualInterestRate, int years);

int main() {
    // Welcome message with flair
    printf("✨ Welcome to the Curiously Creative Mortgage Calculator! ✨\n");
    printf("This program will help you calculate your mortgage payments with style!\n\n");

    double principal, annualInterestRate;
    int years;

    // User input
    printf("Please enter the principal amount (loan amount): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percent): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Enter the term of the loan in years: ");
    scanf("%d", &years);

    // Monthly payment calculation
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double totalPayment = monthlyPayment * years * 12;
    double totalInterest = totalPayment - principal;

    // Display results
    displayResults(monthlyPayment, totalPayment, totalInterest);

    // Amortization schedule
    printf("\nWould you like to see the amortization schedule? (1 for yes, 0 for no): ");
    int showAmortization;
    scanf("%d", &showAmortization);

    if (showAmortization == 1) {
        calculateAmortizationSchedule(principal, annualInterestRate, years);
    }

    printf("\nThank you for using the Curiously Creative Mortgage Calculator!\n");
    return 0;
}

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyRate = (annualInterestRate / 100) / 12; // convert annual rate to monthly
    int numberOfPayments = years * 12;

    // Calculation using the formula for monthly mortgage payment
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

// Function to display the results
void displayResults(double monthlyPayment, double totalPayment, double totalInterest) {
    printf("\n🎉 Here are your findings! 🎉\n");
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over %d years: $%.2f\n", (int)(totalPayment / 12 / monthlyPayment), totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

// Function to calculate amortization schedule
void calculateAmortizationSchedule(double principal, double annualInterestRate, int years) {
    printf("\n📅 Amortization Schedule 📅\n");
    printf("Month\tPayment\t\tPrincipal\tInterest\tBalance\n");

    double monthlyRate = (annualInterestRate / 100) / 12;
    int numberOfPayments = years * 12;
    double balance = principal;

    for (int month = 1; month <= numberOfPayments; month++) {
        double interest = balance * monthlyRate;
        double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
        double principalPayment = monthlyPayment - interest;

        // Update balance
        balance -= principalPayment;

        // Ensure balance doesn't go negative
        if (balance < 0) {
            balance = 0;
        }

        // Print month details
        printf("%d\t$%.2f\t\t$%.2f\t\t$%.2f\t\t$%.2f\n", month, monthlyPayment, principalPayment, interest, balance);
    }
}