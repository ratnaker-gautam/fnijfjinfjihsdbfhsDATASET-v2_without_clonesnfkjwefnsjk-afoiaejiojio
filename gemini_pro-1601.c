//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: statistical
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int main() {
    // Define the variables
    double principal, interest, duration, payment, balance, totalInterest = 0;
    int months;

    // Get the input from the user
    printf("\nEnter the principal amount: ");
    scanf("%lf", &principal);
    printf("\nEnter the interest rate (in percentage): ");
    scanf("%lf", &interest);
    printf("\nEnter the duration of the loan (in years): ");
    scanf("%lf", &duration);

    // Calculate the monthly interest rate
    interest /= 100.0;
    interest /= 12.0;

    // Calculate the number of months
    months = duration * 12;

    // Calculate the monthly payment
    payment = principal * interest * pow((1 + interest), months) / (pow((1 + interest), months) - 1);

    // Print the payment schedule
    printf("\n\nPayment Schedule:\n");
    printf("----------------------------------------------------------------------\n");
    printf("| Month | Balance | Payment | Interest | Principal |\n");
    printf("----------------------------------------------------------------------\n");

    // Calculate the balance, payment, interest, and principal for each month
    for (int i = 1; i <= months; i++) {
        balance = principal * pow((1 + interest), i - 1);
        interest = balance * interest;
        principal = payment - interest;

        // Update the total interest
        totalInterest += interest;

        // Print the results
        printf("| %3d | %9.2lf | %9.2lf | %9.2lf | %9.2lf |\n", i, balance, payment, interest, principal);
    }

    // Print the total interest
    printf("\n\nTotal Interest: %9.2lf\n", totalInterest);

    return 0;
}