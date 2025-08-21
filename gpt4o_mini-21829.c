//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Alan Turing
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("Welcome to the Alan Turing Mortgage Calculator!\n");
    printf("This program will help you calculate your monthly mortgage payment.\n\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    // Convert annual interest rate to a monthly interest rate and divide by 100
    double monthlyInterestRate = (annualInterestRate / 100) / 12;

    // Calculate the monthly payment using the formula
    double monthlyPayment = (principal * monthlyInterestRate) / 
                            (1 - pow(1 + monthlyInterestRate, -numberOfPayments));

    return monthlyPayment;
}

void getInput(double *principal, double *annualInterestRate, int *loanTermYears) {
    printf("Please enter the principal amount (loan amount): ");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);
    
    printf("Specify the loan term (in years): ");
    scanf("%d", loanTermYears);
}

int main() {
    double principal, annualInterestRate;
    int loanTermYears, numberOfPayments;
    
    displayWelcomeMessage();

    // Get user input
    getInput(&principal, &annualInterestRate, &loanTermYears);

    // Calculate total number of payments (months)
    numberOfPayments = loanTermYears * 12;

    // Calculate the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    
    // Display the results
    printf("\nCalculation Results:\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", loanTermYears);
    printf("Number of Payments: %d\n", numberOfPayments);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);

    // Optional: Amortization schedule (to enhance the program)
    printf("\nOptional Amortization Schedule - First 5 Payments:\n");
    printf("Month\tPayment\t\tPrincipal\tInterest\tRemaining Balance\n");

    double remainingBalance = principal;
    for (int month = 1; month <= 5; month++) {
        double interestForThisMonth = remainingBalance * ((annualInterestRate / 100) / 12);
        double principalForThisMonth = monthlyPayment - interestForThisMonth;
        
        if (remainingBalance < monthlyPayment) {
            monthlyPayment = remainingBalance + interestForThisMonth; // Adjust to final payment amount
            principalForThisMonth = remainingBalance; // All remaining balance paid
        }
        
        remainingBalance -= principalForThisMonth; // Decrease the remaining balance

        printf("%d\t$%.2f\t$%.2f\t$%.2f\t$%.2f\n", month, monthlyPayment, principalForThisMonth,
               interestForThisMonth, remainingBalance);
    }

    printf("\nThank you for using the Alan Turing Mortgage Calculator!\n");
    return 0;
}