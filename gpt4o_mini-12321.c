//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: single-threaded
#include <stdio.h>
#include <math.h>

// Function to calculate the monthly mortgage payment
double calculateMonthlyPayment(double loanAmount, double annualInterestRate, int loanTermYears) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = loanTermYears * 12;
    double monthlyPayment = (loanAmount * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalPayments));
    return monthlyPayment;
}

// Function to print the amortization schedule
void printAmortizationSchedule(double loanAmount, double annualInterestRate, int loanTermYears, double monthlyPayment) {
    double balance = loanAmount;
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    
    printf("\nAmortization Schedule:\n");
    printf("-----------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "Payment#", "Principal", "Interest", "Total Payment", "Balance");
    printf("-----------------------------------------------------\n");

    for (int i = 1; i <= loanTermYears * 12; i++) {
        double interestPayment = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        balance -= principalPayment;

        if (balance < 0) {
            balance = 0;
        }
        
        printf("%-10d %-10.2f %-10.2f %-10.2f %-10.2f\n", 
                i, principalPayment, interestPayment, monthlyPayment, balance);
    }
    printf("-----------------------------------------------------\n");
}

// Main function to drive the program
int main() {
    double loanAmount;
    double annualInterestRate;
    int loanTermYears;

    // Get user input for loan amount
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount: $");
    scanf("%lf", &loanAmount);

    // Get user input for annual interest rate
    printf("Please enter the annual interest rate (as a percentage): ");
    scanf("%lf", &annualInterestRate);
    
    // Get user input for loan term in years
    printf("Please enter the loan term in years: ");
    scanf("%d", &loanTermYears);
    
    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(loanAmount, annualInterestRate, loanTermYears);

    // Display the monthly payment
    printf("\nYour monthly payment will be: $%.2f\n", monthlyPayment);

    // Print the amortization schedule
    printAmortizationSchedule(loanAmount, annualInterestRate, loanTermYears, monthlyPayment);
    
    return 0;
}