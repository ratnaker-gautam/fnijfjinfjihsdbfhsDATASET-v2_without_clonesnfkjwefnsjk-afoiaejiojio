//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: ephemeral
#include <stdio.h>

#define PI 3.14159

// Function to calculate monthly payment
double calculateMonthlyPayment(double loanAmount, double interestRate, int term) {
    double monthlyRate = interestRate / 12;
    double numPayments = term * 12;
    double payment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -numPayments));
    return payment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double loanAmount, double interestRate, int term) {
    double monthlyRate = interestRate / 12;
    double numPayments = term * 12;
    double totalInterest = (loanAmount * monthlyRate * numPayments) - loanAmount;
    return totalInterest;
}

// Function to calculate amortization schedule
void amortizationSchedule(double loanAmount, double interestRate, int term, double payment) {
    double monthlyRate = interestRate / 12;
    double numPayments = term * 12;
    double balance = loanAmount;

    printf("\nAmortization Schedule\n");
    printf("Payment\t\tBalance\n");
    printf("--------------------\n");

    for (int i = 1; i <= numPayments; i++) {
        double interest = balance * monthlyRate;
        double principal = payment - interest;
        balance -= principal;

        printf("%d\t\t$%.2f\n", i, balance);
    }
}

int main() {
    double loanAmount, interestRate, term, payment;

    // Get user input
    printf("Enter loan amount: ");
    scanf("%lf", &loanAmount);
    printf("Enter interest rate: ");
    scanf("%lf", &interestRate);
    printf("Enter term (in years): ");
    scanf("%d", &term);

    // Calculate monthly payment
    payment = calculateMonthlyPayment(loanAmount, interestRate, term);

    // Display results
    printf("\nResults:\n");
    printf("Monthly Payment: $%.2f\n", payment);
    printf("Total Interest Paid: $%.2f\n", calculateTotalInterest(loanAmount, interestRate, term));

    // Display amortization schedule
    amortizationSchedule(loanAmount, interestRate, term, payment);

    return 0;
}