//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {

    // Initialize variables
    double principal, rate, term, payment;
    int choice;

    // Get user input for loan amount
    printf("Enter the loan amount: ");
    scanf("%lf", &principal);

    // Get user input for interest rate
    printf("Enter the interest rate: ");
    scanf("%lf", &rate);

    // Get user input for loan term
    printf("Enter the loan term (in years): ");
    scanf("%d", &term);

    // Calculate monthly payment
    payment = (principal * rate) / (1 - pow(1 + rate, -term * 12));

    // Display loan summary
    printf("\nLoan Summary:\n");
    printf("Loan amount: $%.2lf\n", principal);
    printf("Interest rate: %.2lf%%\n", rate * 100);
    printf("Loan term: %d years\n", term);
    printf("Monthly payment: $%.2lf\n\n", payment);

    // Ask user if they want to save the loan summary to a file
    printf("Do you want to save the loan summary to a file? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {

        // Open file for writing
        FILE *file;
        file = fopen("loan_summary.txt", "w");

        // Write loan summary to file
        fprintf(file, "Loan amount: $%.2lf\n", principal);
        fprintf(file, "Interest rate: %.2lf%%\n", rate * 100);
        fprintf(file, "Loan term: %d years\n", term);
        fprintf(file, "Monthly payment: $%.2lf\n", payment);

        // Close file
        fclose(file);
        printf("\nLoan summary saved to file.\n");

    } else {
        printf("\nLoan summary not saved.\n");
    }

    return 0;
}