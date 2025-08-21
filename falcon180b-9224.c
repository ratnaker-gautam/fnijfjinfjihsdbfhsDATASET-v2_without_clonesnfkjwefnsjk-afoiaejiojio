//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    double principal, rate, term, payment, total_payment, total_interest;
    int choice;

    // Initialize variables
    principal = 0;
    rate = 0;
    term = 0;
    payment = 0;
    total_payment = 0;
    total_interest = 0;

    // Get user input for principal, rate, and term
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &rate);

    printf("Enter the loan term (in years): ");
    scanf("%d", &term);

    // Calculate monthly rate
    rate = rate / 1200;

    // Calculate number of payments
    int payments = term * 12;

    // Calculate monthly payment
    payment = (principal * rate) / (1 - pow(1 + rate, -payments));

    // Calculate total payment
    total_payment = payment * payments;

    // Calculate total interest
    total_interest = total_payment - principal;

    // Display results
    printf("\nMonthly Payment: $%.2f\n", payment);
    printf("Total Payment: $%.2f\n", total_payment);
    printf("Total Interest: $%.2f\n", total_interest);

    // Ask user if they want to save the results to a file
    printf("\nDo you want to save the results to a file? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        FILE *file;
        file = fopen("mortgage_results.txt", "w");

        if (file == NULL) {
            printf("\nError: Could not open file.\n");
        } else {
            fprintf(file, "Principal: $%.2f\n", principal);
            fprintf(file, "Annual Interest Rate: %.2f%%\n", rate * 100);
            fprintf(file, "Loan Term: %d years\n", term);
            fprintf(file, "Monthly Payment: $%.2f\n", payment);
            fprintf(file, "Total Payment: $%.2f\n", total_payment);
            fprintf(file, "Total Interest: $%.2f\n", total_interest);

            fclose(file);
            printf("\nResults saved to mortgage_results.txt.\n");
        }
    } else {
        printf("\nResults not saved.\n");
    }

    return 0;
}