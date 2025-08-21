//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: statistical
#include <stdio.h>
#include <math.h>

#define MAX_HIST_VALUES 100

// Structure to hold mortgage data
typedef struct {
    double principal; // Total loan amount
    double annualInterestRate; // Annual interest rate (percentage)
    int totalPayments; // Total number of payments (months)
} Mortgage;

// Function to calculate monthly payment
double calculateMonthlyPayment(Mortgage mortgage) {
    double monthlyInterestRate = mortgage.annualInterestRate / 100 / 12;
    double payment = (mortgage.principal * monthlyInterestRate) / 
                     (1 - pow(1 + monthlyInterestRate, -mortgage.totalPayments));
    return payment;
}

// Function to display mortgage schedule
void displayMortgageSchedule(Mortgage mortgage) {
    double balance = mortgage.principal;
    double monthlyPayment = calculateMonthlyPayment(mortgage);
    double monthlyInterestRate = mortgage.annualInterestRate / 100 / 12;
    double totalInterestPaid = 0.0;

    printf("\nMortgage Schedule:\n");
    printf("Payment # | Payment | Interest | Principal | Remaining Balance\n");
    printf("----------------------------------------------------------\n");

    for (int i = 1; i <= mortgage.totalPayments; i++) {
        double interest = balance * monthlyInterestRate;
        double principal = monthlyPayment - interest;
        balance -= principal;
        totalInterestPaid += interest;

        printf("%9d | %9.2f | %8.2f | %9.2f | %14.2f\n", 
               i, monthlyPayment, interest, principal, balance < 0 ? 0.0 : balance);
    }

    printf("----------------------------------------------------------\n");
    printf("Total Interest Paid: %.2f\n", totalInterestPaid);
}

// Function to display statistics
void displayStatistics(double monthlyPayment, int totalPayments) {
    printf("\nStatistics:\n");
    printf("Total Payments: %d months\n", totalPayments);
    printf("Total Amount Paid: %.2f\n", monthlyPayment * totalPayments);
    printf("Total Interest Paid: %.2f\n", (monthlyPayment * totalPayments) - (monthlyPayment * totalPayments));
}

int main() {
    Mortgage mortgage;
    double monthlyPayment;
    
    // User input
    printf("Enter principal amount of loan: ");
    scanf("%lf", &mortgage.principal);
    
    printf("Enter annual interest rate (in percentage): ");
    scanf("%lf", &mortgage.annualInterestRate);
    
    printf("Enter total number of payments (in months): ");
    scanf("%d", &mortgage.totalPayments);
    
    // Calculation
    monthlyPayment = calculateMonthlyPayment(mortgage);
    
    // Output results
    printf("\nMonthly Payment: %.2f\n", monthlyPayment);
    
    // Display mortgage schedule
    displayMortgageSchedule(mortgage);
    
    // Display statistics
    displayStatistics(monthlyPayment, mortgage.totalPayments);
    
    return 0;
}