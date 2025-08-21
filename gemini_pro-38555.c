//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: creative
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

int main() {

    // Welcome the user to the mortgage calculator
    printf("Welcome to the Mortgage Calculator!\n");
    printf("----------------------------------\n\n");

    // Get the user's input
    double principal;
    double interest;
    int years;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (in %%): ");
    scanf("%lf", &interest);

    printf("Enter the loan term (in years): ");
    scanf("%d", &years);

    // Calculate the monthly payment
    double monthlyPayment;
    interest = interest / 100 / 12;
    monthlyPayment = principal * interest * pow(1 + interest, years) / (pow(1 + interest, years) - 1);

    // Print the monthly payment
    printf("\nYour monthly payment is: $%.2f\n", monthlyPayment);

    // Calculate the total amount paid
    double totalPaid;
    totalPaid = monthlyPayment * years * 12;

    // Print the total amount paid
    printf("The total amount you will pay over the life of the loan is: $%.2f\n", totalPaid);

    // Calculate the total interest paid
    double totalInterestPaid;
    totalInterestPaid = totalPaid - principal;

    // Print the total interest paid
    printf("The total interest you will pay over the life of the loan is: $%.2f\n", totalInterestPaid);

    // Thank the user for using the calculator
    printf("\nThank you for using the Mortgage Calculator!\n");

    return 0;
}