//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: scientific
#include <stdio.h>
#include <math.h>

#define MAX_LOAN_PERIOD_YEARS 30
#define MIN_LOAN_PERIOD_YEARS 1

typedef struct {
    double principal;      // Initial amount of loan
    double annualInterest; // Annual interest rate in percentage
    int loanPeriod;        // Loan period in years
} Mortgage;

void calculateMonthlyPayment(Mortgage mortgage, double *monthlyPayment) {
    double monthlyInterest = mortgage.annualInterest / 100 / 12; // Monthly interest rate
    int totalPayments = mortgage.loanPeriod * 12;                  // Total number of payments

    // Monthly payment calculation using the formula: M = P[r(1 + r)^n] / [(1 + r)^n – 1]
    *monthlyPayment = (mortgage.principal * monthlyInterest * pow(1 + monthlyInterest, totalPayments)) /
                      (pow(1 + monthlyInterest, totalPayments) - 1);
}

void displaySchedule(Mortgage mortgage, double monthlyPayment) {
    double remainingBalance = mortgage.principal;
    double totalInterestPaid = 0;
    double monthlyInterest;
    
    printf("\nAmortization Schedule:\n");
    printf("---------------------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "Month", "Payment", "Interest", "Principal", "Balance");
    printf("---------------------------------------------------------------\n");
    
    for (int month = 1; month <= mortgage.loanPeriod * 12; month++) {
        monthlyInterest = (remainingBalance * mortgage.annualInterest / 100) / 12;
        double principalPayment = monthlyPayment - monthlyInterest;

        remainingBalance -= principalPayment;
        totalInterestPaid += monthlyInterest;

        printf("%-10d $%-9.2f $%-9.2f $%-9.2f $%-9.2f\n", month, monthlyPayment,
               monthlyInterest, principalPayment, remainingBalance);
    }

    printf("---------------------------------------------------------------\n");
    printf("Total Interest Paid: $%.2f\n", totalInterestPaid);
}

int main() {
    Mortgage mortgage;

    printf("Welcome to the Mortgage Calculator\n");
    printf("Please input the following details:\n");

    printf("Principal (Loan Amount) in dollars: ");
    scanf("%lf", &mortgage.principal);
    
    printf("Annual Interest Rate (%) : ");
    scanf("%lf", &mortgage.annualInterest);
    
    printf("Loan Period (1 to 30 years): ");
    scanf("%d", &mortgage.loanPeriod);

    // Validating loan period input
    if (mortgage.loanPeriod < MIN_LOAN_PERIOD_YEARS || mortgage.loanPeriod > MAX_LOAN_PERIOD_YEARS) {
        printf("Invalid loan period. Please enter a value between %d and %d.\n", MIN_LOAN_PERIOD_YEARS, MAX_LOAN_PERIOD_YEARS);
        return 1; // Exit the program with an error code
    }

    double monthlyPayment;
    calculateMonthlyPayment(mortgage, &monthlyPayment);

    printf("\n-----------------------------------\n");
    printf("Your monthly payment is: $%.2f\n", monthlyPayment);
    printf("-----------------------------------\n");
    
    displaySchedule(mortgage, monthlyPayment);

    return 0;
}