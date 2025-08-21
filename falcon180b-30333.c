//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <locale.h>

int main() {
    double loanAmount, interestRate, termInYears, monthlyPayment, totalInterest, totalPayment;
    char choice;

    // Set locale to en_US.UTF-8
    setlocale(LC_ALL, "en_US.UTF-8");

    // Prompt user to enter loan amount
    printf("Enter the loan amount: ");
    scanf("%lf", &loanAmount);

    // Prompt user to enter interest rate
    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &interestRate);

    // Convert interest rate to decimal
    interestRate /= 100;

    // Prompt user to enter term in years
    printf("Enter the term in years: ");
    scanf("%lf", &termInYears);

    // Calculate monthly payment
    monthlyPayment = loanAmount * interestRate / (1 - pow(1 + interestRate, -termInYears * 12));

    // Calculate total interest
    totalInterest = monthlyPayment * termInYears * 12 - loanAmount;

    // Calculate total payment
    totalPayment = monthlyPayment * termInYears * 12;

    // Display results
    printf("Monthly Payment: %.2lf\n", monthlyPayment);
    printf("Total Interest: %.2lf\n", totalInterest);
    printf("Total Payment: %.2lf\n", totalPayment);

    // Ask user if they want to save the results to a file
    printf("Do you want to save the results to a file? (y/n): ");
    scanf(" %c", &choice);

    if (tolower(choice) == 'y') {
        FILE *file;
        char filename[50];

        // Prompt user to enter filename
        printf("Enter the filename: ");
        scanf("%s", filename);

        // Open file for writing
        file = fopen(filename, "w");

        // Write results to file
        fprintf(file, "Loan Amount: %.2lf\n", loanAmount);
        fprintf(file, "Interest Rate: %.2lf%%\n", interestRate * 100);
        fprintf(file, "Term in Years: %.2lf\n", termInYears);
        fprintf(file, "Monthly Payment: %.2lf\n", monthlyPayment);
        fprintf(file, "Total Interest: %.2lf\n", totalInterest);
        fprintf(file, "Total Payment: %.2lf\n", totalPayment);

        // Close file
        fclose(file);
        printf("Results saved to file.\n");
    } else {
        printf("Results not saved to file.\n");
    }

    return 0;
}