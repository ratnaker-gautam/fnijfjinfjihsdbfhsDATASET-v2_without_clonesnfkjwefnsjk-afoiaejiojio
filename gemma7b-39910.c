//Gemma-7B DATASET v1.0 Category: Mortgage Calculator ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

int main()
{
    double home_price, down_payment, interest_rate, monthly_payment, years, principal, interest, total_interest, total_cost;

    // Gather input from the user
    printf("Enter the home price: ");
    scanf("%lf", &home_price);

    printf("Enter the down payment percentage: ");
    scanf("%lf", &down_payment);

    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter the number of years: ");
    scanf("%lf", &years);

    // Calculate the down payment
    down_payment = home_price * down_payment / 100;

    // Calculate the principal
    principal = home_price - down_payment;

    // Calculate the interest
    interest = principal * interest_rate * years / 100;

    // Calculate the monthly payment
    monthly_payment = principal * interest_rate / 12 + down_payment / years;

    // Calculate the total interest
    total_interest = interest * years;

    // Calculate the total cost
    total_cost = home_price + total_interest - down_payment;

    // Display the results
    printf("---------------------------------------------------------\n");
    printf("Home Price: $%.2lf\n", home_price);
    printf("Down Payment: $%.2lf\n", down_payment);
    printf("Interest Rate: %.2lf%\n", interest_rate);
    printf("Number of Years: %.2lf\n", years);
    printf("Monthly Payment: $%.2lf\n", monthly_payment);
    printf("Total Interest: $%.2lf\n", total_interest);
    printf("Total Cost: $%.2lf\n", total_cost);
    printf("---------------------------------------------------------\n");

    return 0;
}