//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, rate, term, payment, interest;
    int choice;
    char answer;

    // Get user input for principal, rate, and term
    printf("Enter the principal amount: $");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &rate);

    printf("Enter the term of the mortgage in years: ");
    scanf("%d", &term);

    // Calculate the monthly interest rate
    rate = rate / 1200;

    // Calculate the monthly payment
    payment = principal * rate * pow(1 + rate, term) / (1 - pow(1 + rate, term));

    // Calculate the total interest paid
    interest = payment * term - principal;

    // Display the monthly payment
    printf("The monthly payment is $%.2lf.\n", payment);

    // Display the total interest paid
    printf("The total interest paid is $%.2lf.\n", interest);

    // Ask user if they want to save the results to a file
    printf("Do you want to save the results to a file? (y/n): ");
    scanf(" %c", &answer);

    if (answer == 'y' || answer == 'Y') {
        FILE *file;
        file = fopen("mortgage_results.txt", "w");

        fprintf(file, "Principal: $%.2lf\n", principal);
        fprintf(file, "Annual interest rate: %.2lf%%\n", rate * 100);
        fprintf(file, "Term: %d years\n", term);
        fprintf(file, "Monthly payment: $%.2lf\n", payment);
        fprintf(file, "Total interest paid: $%.2lf\n", interest);

        fclose(file);
        printf("Results saved to file.\n");
    } else {
        printf("Results not saved.\n");
    }

    return 0;
}