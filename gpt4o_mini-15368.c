//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: medieval
#include <stdio.h>
#include <math.h>

int main() {
    // Declare variables for the noble's quest for a mortgage
    double principal; // The amount of gold required
    double annual_rate; // The interest that the kingdom shall charge
    double years; // The number of seasons the noble shall repay
    int num_payments; // Number of royal treasures to be presented
    double monthly_payment; // The monthly treasure given to the kingdom
    double total_payment; // Total treasure paid over the years
    double total_interest; // Total interest enriched by the kingdom

    // Introduce the noble's quest
    printf("A Noble's Mortgage Calculator from the Kingdom of Clandia\n");
    printf("---------------------------------------------------------\n");

    // Gather inputs from the noble
    printf("Enter the principal amount (in gold coins): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annual_rate);

    printf("Enter the duration of the mortgage (in years): ");
    scanf("%lf", &years);

    // Calculate the number of royal payments per year, commonly 12
    num_payments = 12 * years;

    // Convert annual interest rate to a monthly interest rate (in decimal)
    double monthly_rate = (annual_rate / 100) / 12;

    // Calculate the monthly payment using the formula derived from the scrolls of mathematics
    if (annual_rate == 0) {
        monthly_payment = principal / num_payments;
    } else {
        monthly_payment = principal * (monthly_rate * pow(1 + monthly_rate, num_payments)) / (pow(1 + monthly_rate, num_payments) - 1);
    }

    // Total payment made over the duration
    total_payment = monthly_payment * num_payments;

    // Total interest paid to the kingdom, for their generosity
    total_interest = total_payment - principal;

    // Present the results to the noble
    printf("\nThy Quest Results:\n");
    printf("-------------------\n");
    printf("Monthly Payment: %.2lf gold coins\n", monthly_payment);
    printf("Total Payment: %.2lf gold coins\n", total_payment);
    printf("Total Interest: %.2lf gold coins\n", total_interest);

    // Close the quest with gratitude
    printf("\nThank you for using the Noble's Mortgage Calculator.\nMay your coffers never run dry, noble of Clandia!\n");

    return 0;
}