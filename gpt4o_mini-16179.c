//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>

#define MAX_YEARS 30
#define MAX_LOAN 1000000.0
#define MIN_LOAN 1000.0
#define INTEREST_RATE 0.01   // Base interest rate for calculations
#define PAYMENT_FREQUENCY 12  // Monthly payments

double calculateMonthlyPayment(double principal, double annualInterestRate, int totalPayments) {
    double monthlyInterestRate = annualInterestRate / PAYMENT_FREQUENCY;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalPayments));
}

void printAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years * PAYMENT_FREQUENCY);
    double balance = principal;
    double totalInterest = 0.0;
    
    printf("\nAmortization Schedule for a Loan:\n");
    printf("-------------------------------------------------\n");
    printf("Payment # | Interest Paid | Principal Paid | Balance\n");
    printf("-------------------------------------------------\n");
    
    for (int paymentNumber = 1; paymentNumber <= years * PAYMENT_FREQUENCY; paymentNumber++) {
        double monthlyInterest = balance * (annualInterestRate / PAYMENT_FREQUENCY);
        double principalPaid = monthlyPayment - monthlyInterest;
        balance -= principalPaid;
        totalInterest += monthlyInterest;
        
        printf("%9d | %14.2f | %14.2f | %10.2f\n", 
                paymentNumber, 
                monthlyInterest, 
                principalPaid, 
                balance > 0 ? balance : 0.00);
    }
    
    printf("-------------------------------------------------\n");
    printf("Total Interest Paid: %.2f\n", totalInterest);
    printf("Total Amount Paid: %.2f\n", totalInterest + principal);
}

int main() {
    double loanAmount = 0.0;
    double interestRate = INTEREST_RATE;
    int loanTerm = 0;
    
    printf("Welcome to the Mortgage Calculator!\n");
    
    // Loan amount input
    do {
        printf("Enter the loan amount (%f to %f): ", MIN_LOAN, MAX_LOAN);
        scanf("%lf", &loanAmount);
        if (loanAmount < MIN_LOAN || loanAmount > MAX_LOAN) {
            printf("Invalid loan amount. Please try again.\n");
        }
    } while (loanAmount < MIN_LOAN || loanAmount > MAX_LOAN);
    
    // Annual interest rate input
    printf("Enter the annual interest rate (e.g., 5 for 5%%): ");
    scanf("%lf", &interestRate);
    interestRate /= 100.0; // Convert to a decimal
    
    // Loan term input
    do {
        printf("Enter the loan term in years (1 to %d): ", MAX_YEARS);
        scanf("%d", &loanTerm);
        if (loanTerm < 1 || loanTerm > MAX_YEARS) {
            printf("Invalid loan term. Please try again.\n");
        }
    } while (loanTerm < 1 || loanTerm > MAX_YEARS);
    
    // Monthly payment calculation
    double monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, loanTerm * PAYMENT_FREQUENCY);
    printf("\nMonthly Payment: %.2f\n", monthlyPayment);
    
    // Print amortization schedule
    printAmortizationSchedule(loanAmount, interestRate, loanTerm);

    printf("Thank you for using the Mortgage Calculator!\n");
    return 0;
}