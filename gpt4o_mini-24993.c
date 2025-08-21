//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: future-proof
#include <stdio.h>
#include <math.h>

void displayInstructions();
double calculateMonthlyPayment(double principal, double annualRate, int years);
void collectLoanDetails(double *principal, double *annualRate, int *years);
void displayAmortizationSchedule(double principal, double monthlyPayment, double annualRate, int years);

int main() {
    double principal = 0.0;
    double annualRate = 0.0;
    int years = 0;

    printf("Welcome to Future-Proof Mortgage Calculator!\n");
    displayInstructions();
    
    collectLoanDetails(&principal, &annualRate, &years);
    
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    printf("Your monthly payment is: $%.2f\n", monthlyPayment);
    displayAmortizationSchedule(principal, monthlyPayment, annualRate, years);
    
    printf("Thank you for using the Mortgage Calculator!\n");
    return 0;
}

void displayInstructions() {
    printf("Please enter the following loan details:\n");
    printf("1. Principal Amount (Total Loan Amount)\n");
    printf("2. Annual Interest Rate (as a percentage)\n");
    printf("3. Loan Duration (in years)\n");
}

void collectLoanDetails(double *principal, double *annualRate, int *years) {
    printf("Enter Principal Amount: ");
    scanf("%lf", principal);
    
    printf("Enter Annual Interest Rate (in percentage, e.g. 5.5 for 5.5%%): ");
    scanf("%lf", annualRate);
    
    printf("Enter Loan Duration (in years): ");
    scanf("%d", years);
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = (annualRate / 100.0) / 12.0;
    int totalPayments = years * 12;
    
    if (annualRate == 0) {
        return principal / totalPayments;
    }
    
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
    return monthlyPayment;
}

void displayAmortizationSchedule(double principal, double monthlyPayment, double annualRate, int years) {
    double monthlyRate = (annualRate / 100.0) / 12.0;
    double balance = principal;

    printf("\nAmortization Schedule:\n");
    printf("%-10s %-10s %-10s %-10s\n", "Payment#", "Payment", "Principal", "Remaining Balance");

    for (int i = 1; i <= years * 12; i++) {
        double interest = balance * monthlyRate;
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;

        printf("%-10d $%-10.2f $%-10.2f $%-10.2f\n", i, monthlyPayment, principalPayment, balance < 0 ? 0 : balance);
        if (balance < 0) {
            break; // Stop if the balance goes below zero
        }
    }
}