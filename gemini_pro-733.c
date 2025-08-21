//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Welcome the user to the mortgage calculator.
    printf("Welcome to the mortgage calculator!\n\n");

    // Get the user's input.
    double principal, interest_rate, years;
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &interest_rate);
    printf("Enter the number of years: ");
    scanf("%lf", &years);

    // Calculate the monthly payment.
    double monthly_payment = principal * (interest_rate / 1200) / (1 - pow(1 + interest_rate / 1200, -12 * years));

    // Print the monthly payment.
    printf("Your monthly payment is: $%.2f\n", monthly_payment);

    // Calculate the total amount paid.
    double total_amount_paid = monthly_payment * 12 * years;

    // Print the total amount paid.
    printf("The total amount paid is: $%.2f\n", total_amount_paid);

    // Calculate the total amount of interest paid.
    double total_interest_paid = total_amount_paid - principal;

    // Print the total amount of interest paid.
    printf("The total amount of interest paid is: $%.2f\n", total_interest_paid);

    // Ask the user if they want to calculate another mortgage.
    char another;
    printf("Do you want to calculate another mortgage? (y/n): ");
    scanf(" %c", &another);

    // If the user wants to calculate another mortgage, restart the program.
    if (another == 'y') {
        main();
    }

    // Otherwise, exit the program.
    else {
        printf("Thank you for using the mortgage calculator!\n");
        return 0;
    }
}