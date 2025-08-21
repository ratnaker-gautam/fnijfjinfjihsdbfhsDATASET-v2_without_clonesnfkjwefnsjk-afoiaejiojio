//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: random
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int totalPayments) {
    double monthlyInterestRate = annualInterestRate / 12 / 100;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalPayments));
}

// Function to get valid double input from user
double getValidDoubleInput(char *prompt) {
    double value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%lf", &value) == 1 && value > 0) {
            break;
        } else {
            printf("Invalid input. Please enter a positive number.\n");
            while (getchar() != '\n'); // Clear the buffer
        }
    }
    return value;
}

// Function to get valid integer input from user
int getValidIntInput(char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value > 0) {
            break;
        } else {
            printf("Invalid input. Please enter a positive integer.\n");
            while (getchar() != '\n'); // Clear the buffer
        }
    }
    return value;
}

// Function to display the amortization schedule
void displayAmortizationSchedule(double principal, double monthlyPayment, double annualInterestRate, int totalPayments) {
    double monthlyInterestRate = annualInterestRate / 12 / 100;
    double balance = principal;
    
    printf("\nAmortization Schedule:\n");
    printf("Payment\t\tPrincipal\tInterest\tRemaining Balance\n");
    
    for (int i = 1; i <= totalPayments; i++) {
        double interestPayment = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        balance -= principalPayment;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\n", i, principalPayment, interestPayment, (balance < 0 ? 0 : balance));
    }
}

int main() {
    printf("************* Mortgage Calculator *************\n");

    double principal = getValidDoubleInput("Enter the total loan amount (principal): $");
    double annualInterestRate = getValidDoubleInput("Enter the annual interest rate (in %): ");
    int years = getValidIntInput("Enter the number of years for the mortgage: ");
    
    int totalPayments = years * 12;
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, totalPayments);
    
    printf("\nMonthly Payment: $%.2f\n", monthlyPayment);
    
    displayAmortizationSchedule(principal, monthlyPayment, annualInterestRate, totalPayments);
    
    printf("\n***********************************************\n");
    return 0;
}