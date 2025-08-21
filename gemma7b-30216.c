//Gemma-7B DATASET v1.0 Category: Mortgage Calculator ; Style: scientific
#include <stdio.h>
#include <math.h>

int main()
{
    double p, r, t, amort, balance, total_interest, principle_interest, interest_charge;
    char yes_no;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please provide the following information:\n");

    // Get the principal amount
    printf("Principal (amount borrowed): $");
    scanf("%lf", &p);

    // Get the interest rate
    printf("Interest rate (as a decimal): ");
    scanf("%lf", &r);

    // Get the number of years
    printf("Number of years: ");
    scanf("%lf", &t);

    // Calculate the monthly interest rate
    double monthly_rate = r / 12;

    // Calculate the number of payments
    int num_payments = (int)(t * 12);

    // Calculate the amortization
    amort = p * monthly_rate * (1 - pow(1 + monthly_rate, -num_payments)) / (1 - monthly_rate);

    // Calculate the balance
    balance = p - amort;

    // Calculate the total interest
    total_interest = amort - p;

    // Calculate the principle interest
    principle_interest = total_interest - interest_charge;

    // Display the results
    printf("---------------------------------------\n");
    printf("Loan Summary\n");
    printf("---------------------------------------\n");
    printf("Principal: $%.2lf\n", p);
    printf("Amortization: $%.2lf\n", amort);
    printf("Balance: $%.2lf\n", balance);
    printf("Total Interest: $%.2lf\n", total_interest);
    printf("Principle Interest: $%.2lf\n", principle_interest);

    // Ask if the user wants to continue
    printf("Would you like to continue? (Y/N): ");
    scanf("%c", &yes_no);

    // If the user wants to continue, start the process again
    if (yes_no == 'Y')
    {
        main();
    }

    return 0;
}