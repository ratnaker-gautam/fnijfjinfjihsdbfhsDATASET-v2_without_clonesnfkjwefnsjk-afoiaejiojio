//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: light-weight
#include <stdio.h>
#include <math.h>

void displayAmortizationSchedule(float loanAmount, float annualInterestRate, int years, float monthlyPayment) {
    float balance = loanAmount;
    float monthlyInterestRate = annualInterestRate / 12 / 100;
    int totalPayments = years * 12;

    printf("\nAmortization Schedule:\n");
    printf("-----------------------------------------------------\n");
    printf("%-10s%-20s%-20s%-20s%-20s\n", "Payment#", "Principal", "Interest", "Total Payment", "Remaining Balance");
    printf("-----------------------------------------------------\n");

    for (int i = 1; i <= totalPayments; i++) {
        float interest = balance * monthlyInterestRate;
        float principal = monthlyPayment - interest;
        balance -= principal;

        printf("%-10d%-20.2f%-20.2f%-20.2f%-20.2f\n", i, principal, interest, monthlyPayment, balance);
    }
    printf("-----------------------------------------------------\n");
}

float calculateMonthlyPayment(float loanAmount, float annualInterestRate, int years) {
    float monthlyInterestRate = annualInterestRate / 12 / 100;
    int totalPayments = years * 12;

    if (annualInterestRate == 0) {
        return loanAmount / totalPayments;
    }
    return (loanAmount * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalPayments));
}

int main() {
    float loanAmount;
    float annualInterestRate;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");

    // Input loan amount
    printf("Enter the loan amount (e.g., 250000): ");
    while (scanf("%f", &loanAmount) != 1 || loanAmount <= 0) {
        printf("Invalid input. Please enter a positive number for the loan amount: ");
        while (getchar() != '\n'); // Clear input buffer
    }

    // Input annual interest rate
    printf("Enter the annual interest rate (in percentage, e.g., 5.5): ");
    while (scanf("%f", &annualInterestRate) != 1 || annualInterestRate <= 0) {
        printf("Invalid input. Please enter a positive number for the interest rate: ");
        while (getchar() != '\n'); // Clear input buffer
    }

    // Input loan term in years
    printf("Enter the loan term (in years, e.g., 30): ");
    while (scanf("%d", &years) != 1 || years <= 0) {
        printf("Invalid input. Please enter a positive number for the loan term: ");
        while (getchar() != '\n'); // Clear input buffer
    }

    float monthlyPayment = calculateMonthlyPayment(loanAmount, annualInterestRate, years);
    printf("\nYour monthly payment will be: %.2f\n", monthlyPayment);
    displayAmortizationSchedule(loanAmount, annualInterestRate, years, monthlyPayment);

    return 0;
}