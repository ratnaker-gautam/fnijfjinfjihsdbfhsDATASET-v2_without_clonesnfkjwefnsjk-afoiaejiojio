//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Declare variables
    double principal, rate, term, payment;
    int choice;

    // Initialize variables
    principal = 0;
    rate = 0;
    term = 0;
    payment = 0;

    // Get input from user
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (in percentage): ");
    scanf("%lf", &rate);

    printf("Enter the loan term (in years): ");
    scanf("%d", &term);

    // Calculate monthly payment
    payment = principal * rate / (1 - pow(1 + rate, -term * 12)) / 12;

    // Display results
    printf("Monthly payment: $%.2lf\n", payment);
    printf("Total payment: $%.2lf\n", principal * term * payment);

    // Ask user if they want to save results to file
    printf("Do you want to save the results to a file? (y/n) ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        // Open file for writing
        FILE *file = fopen("results.txt", "w");

        // Check if file was successfully opened
        if (file == NULL) {
            printf("Error: could not open file.\n");
        } else {
            // Write results to file
            fprintf(file, "Principal: $%.2lf\n", principal);
            fprintf(file, "Interest rate: %.2lf%%\n", rate * 100);
            fprintf(file, "Loan term: %d years\n", term);
            fprintf(file, "Monthly payment: $%.2lf\n", payment);
            fprintf(file, "Total payment: $%.2lf\n", principal * term * payment);

            // Close file
            fclose(file);
        }
    }

    return 0;
}