//Gemma-7B DATASET v1.0 Category: Mortgage Calculator ; Style: protected
#include <stdio.h>
#include <math.h>

void calculate_mortgage(int principal, int years, float interest_rate)
{
    float monthly_interest_rate, payment, total_payment, interest, principal_balance;

    // Calculate monthly interest rate
    monthly_interest_rate = interest_rate / 12;

    // Calculate payment
    payment = principal * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, - years));

    // Calculate total payment
    total_payment = payment * years * 12;

    // Calculate interest
    interest = total_payment - principal;

    // Calculate principal balance
    principal_balance = principal - interest;

    // Print results
    printf("Principal: $%d\n", principal);
    printf("Years: %d\n", years);
    printf("Interest Rate: %.2f%\n", interest_rate);
    printf("Monthly Payment: $%.2f\n", payment);
    printf("Total Payment: $%.2f\n", total_payment);
    printf("Interest: $%.2f\n", interest);
    printf("Principal Balance: $%.2f\n", principal_balance);
}

int main()
{
    int principal, years;
    float interest_rate;

    // Get input from user
    printf("Enter principal: ");
    scanf("%d", &principal);

    printf("Enter number of years: ");
    scanf("%d", &years);

    printf("Enter interest rate: ");
    scanf("%f", &interest_rate);

    // Calculate mortgage
    calculate_mortgage(principal, years, interest_rate);

    return 0;
}