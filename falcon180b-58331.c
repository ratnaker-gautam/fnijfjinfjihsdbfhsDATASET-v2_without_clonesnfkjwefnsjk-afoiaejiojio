//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>

int main() {
    double loan_amount, interest_rate, monthly_payment, term;
    int choice;

    // Initialize variables
    loan_amount = 0;
    interest_rate = 0;
    monthly_payment = 0;
    term = 0;

    // Prompt user for loan amount
    printf("Enter the loan amount: ");
    scanf("%lf", &loan_amount);

    // Prompt user for interest rate
    printf("Enter the interest rate (as a decimal): ");
    scanf("%lf", &interest_rate);

    // Prompt user for term
    printf("Enter the term (in years): ");
    scanf("%d", &term);

    // Calculate monthly payment
    monthly_payment = loan_amount * interest_rate / (1 - pow(1 + interest_rate, -term));

    // Display results
    printf("\nMonthly payment: $%.2lf\n", monthly_payment);
    printf("Total interest paid: $%.2lf\n", monthly_payment * term - loan_amount);

    // Ask user if they want to calculate another mortgage
    printf("\nDo you want to calculate another mortgage? (y/n): ");
    scanf(" %c", &choice);

    // Loop until user chooses to exit
    while (choice == 'y' || choice == 'Y') {
        // Reset variables
        loan_amount = 0;
        interest_rate = 0;
        monthly_payment = 0;
        term = 0;

        // Prompt user for loan amount
        printf("Enter the loan amount: ");
        scanf("%lf", &loan_amount);

        // Prompt user for interest rate
        printf("Enter the interest rate (as a decimal): ");
        scanf("%lf", &interest_rate);

        // Prompt user for term
        printf("Enter the term (in years): ");
        scanf("%d", &term);

        // Calculate monthly payment
        monthly_payment = loan_amount * interest_rate / (1 - pow(1 + interest_rate, -term));

        // Display results
        printf("\nMonthly payment: $%.2lf\n", monthly_payment);
        printf("Total interest paid: $%.2lf\n", monthly_payment * term - loan_amount);

        // Ask user if they want to calculate another mortgage
        printf("\nDo you want to calculate another mortgage? (y/n): ");
        scanf(" %c", &choice);
    }

    return 0;
}