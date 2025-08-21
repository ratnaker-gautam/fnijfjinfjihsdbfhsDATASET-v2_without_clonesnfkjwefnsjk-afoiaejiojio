//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Ada Lovelace
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    
    if (annualRate == 0.0) // Check for zero interest rate
        return principal / numberOfPayments;
    
    double monthlyPayment = principal * (monthlyRate * pow(1 + monthlyRate, numberOfPayments)) /
                            (pow(1 + monthlyRate, numberOfPayments) - 1);
    
    return monthlyPayment;
}

// Function to display the mortgage schedule
void displaySchedule(double principal, double monthlyPayment, double annualRate, int years) {
    double totalInterest = 0.0;
    double remainingBalance = principal;
    double monthlyRate = annualRate / 100 / 12;
    
    printf("\nAmortization Schedule:\n");
    printf("Payment No\tPrincipal\tInterest\tBalance\n");
    
    for (int paymentNo = 1; paymentNo <= years * 12; paymentNo++) {
        double interest = remainingBalance * monthlyRate;
        double principalPayment = monthlyPayment - interest;
        remainingBalance -= principalPayment;
        totalInterest += interest;
        
        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\n", paymentNo, principalPayment, interest, remainingBalance);
    }
    
    printf("\nTotal Payment: %.2f\n", monthlyPayment * years * 12);
    printf("Total Interest Paid: %.2f\n", totalInterest);
}

int main() {
    double loanAmount;
    double annualInterestRate;
    int loanTerm;

    // User input
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount: ");
    scanf("%lf", &loanAmount);
    printf("Please enter the annual interest rate (%%): ");
    scanf("%lf", &annualInterestRate);
    printf("Please enter the loan term (in years): ");
    scanf("%d", &loanTerm);

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(loanAmount, annualInterestRate, loanTerm);
    
    // Output result
    printf("\nFor a loan amount of %.2f at an annual interest rate of %.2f%% for %d years:\n", 
           loanAmount, annualInterestRate, loanTerm);
    printf("Your monthly payment will be: %.2f\n", monthlyPayment);
    
    // Display the amortization schedule
    displaySchedule(loanAmount, monthlyPayment, annualInterestRate, loanTerm);

    return 0;
}