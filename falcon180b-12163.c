//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, rate, term, payment, total_interest;
    int choice;

    // Get input from user
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &rate);
    printf("Enter the term of the loan (in years): ");
    scanf("%lf", &term);

    // Calculate monthly interest rate
    rate /= 12;

    // Calculate total number of payments
    int num_payments = (int) ceil(term * 12);

    // Calculate monthly payment
    payment = (principal * rate) / (1 - pow(1 + rate, -num_payments));

    // Calculate total interest paid
    total_interest = payment * num_payments - principal;

    // Display results
    printf("\nMonthly Payment: $%.2f\n", payment);
    printf("Total Interest Paid: $%.2f\n", total_interest);

    // Ask user if they want to save results to a file
    printf("\nDo you want to save the results to a file? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        FILE *fp;
        fp = fopen("mortgage_results.txt", "w");

        fprintf(fp, "Principal Amount: $%.2f\n", principal);
        fprintf(fp, "Annual Interest Rate: %.2f%%\n", rate * 100);
        fprintf(fp, "Term of the Loan (in years): %.2f\n", term);
        fprintf(fp, "Monthly Payment: $%.2f\n", payment);
        fprintf(fp, "Total Interest Paid: $%.2f\n", total_interest);

        fclose(fp);
        printf("\nResults saved to mortgage_results.txt.\n");
    }

    return 0;
}