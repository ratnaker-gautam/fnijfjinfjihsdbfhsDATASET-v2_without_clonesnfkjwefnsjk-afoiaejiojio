//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {

    // Initialize variables
    double principal, interest_rate, monthly_payment, total_payment, term_years, term_months;
    int choice;

    // Get user input
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Please enter the interest rate: ");
    scanf("%lf", &interest_rate);

    // Calculate monthly payment
    monthly_payment = principal * interest_rate / (1 - pow(1 + interest_rate, -12));

    // Calculate total payment
    total_payment = monthly_payment * 12 * term_years;

    // Calculate term in months
    term_months = term_years * 12;

    // Display results
    printf("\nResults:\n");
    printf("Principal: $%.2f\n", principal);
    printf("Interest Rate: %.2f%%\n", interest_rate * 100);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Payment: $%.2f\n", total_payment);
    printf("Term (years): %d\n", term_years);
    printf("Term (months): %d\n", term_months);

    // Ask user if they want to save or exit
    printf("\nDo you want to save the results? (y/n) ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        printf("\nPlease enter the file name: ");
        char filename[100];
        scanf("%s", filename);
        FILE *fp;
        fp = fopen(filename, "w");
        fprintf(fp, "Principal: $%.2f\n", principal);
        fprintf(fp, "Interest Rate: %.2f%%\n", interest_rate * 100);
        fprintf(fp, "Monthly Payment: $%.2f\n", monthly_payment);
        fprintf(fp, "Total Payment: $%.2f\n", total_payment);
        fprintf(fp, "Term (years): %d\n", term_years);
        fprintf(fp, "Term (months): %d\n", term_months);
        fclose(fp);
        printf("\nResults saved to file %s.\n", filename);
    } else {
        printf("\nExiting program.\n");
    }

    return 0;
}