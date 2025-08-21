//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    // Define variables
    double principal, interest, monthly_payment, total_interest, total_payment, term;
    int choice;

    // Initialize variables
    principal = 0;
    interest = 0;
    monthly_payment = 0;
    total_interest = 0;
    total_payment = 0;
    term = 0;

    // Get user input for mortgage amount
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the mortgage amount: ");
    scanf("%lf", &principal);

    // Get user input for interest rate
    printf("Please enter the interest rate (in percentage): ");
    scanf("%lf", &interest);

    // Get user input for term in years
    printf("Please enter the term of the mortgage (in years): ");
    scanf("%d", &term);

    // Calculate monthly payment
    monthly_payment = (principal * interest) / (1 - pow(1 + interest, -term * 12));

    // Calculate total interest paid
    total_interest = (monthly_payment * term * 12) - principal;

    // Calculate total payment
    total_payment = monthly_payment * term * 12;

    // Display results
    printf("\nMortgage amount: $%.2lf\n", principal);
    printf("Interest rate: %.2lf%%\n", interest * 100);
    printf("Term of mortgage: %d years\n", term);
    printf("Monthly payment: $%.2lf\n", monthly_payment);
    printf("Total interest paid: $%.2lf\n", total_interest);
    printf("Total payment: $%.2lf\n", total_payment);

    // Ask user if they want to try again
    printf("\nDo you want to try again? (y/n): ");
    scanf(" %c", &choice);

    // Repeat program if user chooses to try again
    if (tolower(choice) == 'y') {
        main();
    } else {
        printf("\nThank you for using the Mortgage Calculator!");
        return 0;
    }
}