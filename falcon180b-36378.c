//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: puzzling
#include <stdio.h>
#include <math.h>
#include <string.h>

int main() {
    double mortgage_amount, interest_rate, term_in_years, monthly_payment;
    int i;
    char choice;

    // Initialize variables
    mortgage_amount = 0.0;
    interest_rate = 0.0;
    term_in_years = 0;
    monthly_payment = 0.0;

    // Get user input for mortgage amount
    printf("Enter the mortgage amount: ");
    scanf("%lf", &mortgage_amount);

    // Get user input for interest rate
    printf("Enter the interest rate (as a decimal): ");
    scanf("%lf", &interest_rate);

    // Get user input for term in years
    printf("Enter the term in years: ");
    scanf("%d", &term_in_years);

    // Calculate monthly payment
    monthly_payment = mortgage_amount * (interest_rate / 1200) * pow(1 + (interest_rate / 1200), term_in_years * 12);

    // Display results
    printf("\nMonthly Payment: $%.2lf\n", monthly_payment);

    // Ask user if they want to save the results to a file
    printf("\nDo you want to save the results to a file? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        FILE *file;
        file = fopen("mortgage_results.txt", "w");

        if (file == NULL) {
            printf("\nError: could not open file.\n");
        } else {
            fprintf(file, "Mortgage amount: $%.2lf\n", mortgage_amount);
            fprintf(file, "Interest rate: %.2lf%%\n", interest_rate * 100);
            fprintf(file, "Term in years: %d years\n", term_in_years);
            fprintf(file, "Monthly payment: $%.2lf\n", monthly_payment);

            fclose(file);
            printf("\nResults saved to file.\n");
        }
    }

    return 0;
}