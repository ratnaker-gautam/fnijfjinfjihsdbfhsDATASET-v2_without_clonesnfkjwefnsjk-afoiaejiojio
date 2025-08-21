//Gemma-7B DATASET v1.0 Category: Mortgage Calculator ; Style: futuristic
#include <stdio.h>
#include <math.h>

#define PI 3.14159

int main()
{
    float principal, rate, time, monthly_payment, total_interest;
    char payment_type;

    printf("Welcome to the Futuristic Mortgage Calculator!\n");

    // Get the loan amount
    printf("Enter the loan amount: ");
    scanf("%f", &principal);

    // Get the interest rate
    printf("Enter the interest rate (as a decimal): ");
    scanf("%f", &rate);

    // Get the loan duration
    printf("Enter the loan duration (in years): ");
    scanf("%f", &time);

    // Get the payment type
    printf("Select the payment type:\n");
    printf("1. Monthly\n");
    printf("2. Bi-weekly\n");
    printf("3. Weekly\n");
    scanf("%c", &payment_type);

    // Calculate the monthly interest rate
    float monthly_rate = rate / 12;

    // Calculate the number of payments
    int num_payments = time * 12;

    // Calculate the total interest
    total_interest = principal * monthly_rate * num_payments;

    // Calculate the monthly payment
    monthly_payment = principal * monthly_rate / (1 - pow(1 + monthly_rate, -num_payments));

    // Display the results
    printf("---------------------------------------------------\n");
    printf("Loan Amount: $%.2f\n", principal);
    printf("Interest Rate: %.2f%\n", rate);
    printf("Loan Duration: %.2f years\n", time);
    printf("Payment Type: %c\n", payment_type);
    printf("Total Interest: $%.2f\n", total_interest);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("---------------------------------------------------\n");

    return 0;
}