//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: complete
#include <stdio.h>
#include <math.h>

// Function to calculate the monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int years) {
    double monthlyInterestRate = interestRate / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

// Function to print the amortization schedule
void printAmortizationSchedule(double principal, double interestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, years);

    // Initialize the variables
    double balance = principal;
    double totalInterestPaid = 0;
    double totalPrincipalPaid = 0;

    // Print the header
    printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");

    // Loop through each month
    for (int i = 1; i <= years * 12; i++) {
        // Calculate the interest and principal for the month
        double interest = balance * (interestRate / 12);
        double principalPaid = monthlyPayment - interest;

        // Update the balance
        balance -= principalPaid;

        // Update the totals
        totalInterestPaid += interest;
        totalPrincipalPaid += principalPaid;

        // Print the row
        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", i, monthlyPayment, interest, principalPaid, balance);
    }

    // Print the totals
    printf("\nTotal interest paid: %.2f\n", totalInterestPaid);
    printf("Total principal paid: %.2f\n", totalPrincipalPaid);
}

// Main function
int main() {
    // Get the input from the user
    double principal;
    double interestRate;
    int years;
    printf("Enter the principal: ");
    scanf("%lf", &principal);
    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &interestRate);
    printf("Enter the number of years: ");
    scanf("%d", &years);

    // Calculate the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, years);

    // Print the monthly payment
    printf("The monthly payment is: %.2f\n", monthlyPayment);

    // Print the amortization schedule
    printAmortizationSchedule(principal, interestRate, years);

    return 0;
}