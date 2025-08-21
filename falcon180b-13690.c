//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

int main() {
    double P, r, n, t;
    char choice;

    //initialize variables
    P = 0;
    r = 0;
    n = 0;
    t = 0;

    //get user input for principal, rate, and time
    printf("Enter principal amount: ");
    scanf("%lf", &P);
    printf("Enter interest rate: ");
    scanf("%lf", &r);
    printf("Enter loan term in years: ");
    scanf("%lf", &n);

    //calculate total interest
    t = P * (r / 1200) * (pow((1 + (r / 1200)), n * 12)) - P;

    //display results
    printf("\nMonthly Payment: $%.2f\n", P * (r / 1200) * ((pow((1 + (r / 1200)), n * 12)) / (PI * (pow((1 + (r / 1200)), n * 12) - 1))));
    printf("Total Interest: $%.2f\n", t);
    printf("Amortization Schedule:\n");

    //display amortization schedule
    for (int i = 1; i <= n * 12; i++) {
        printf("%d ", i);
        if (i % 12 == 0) {
            printf("\n");
        }
    }

    //ask user if they want to save results to a file
    printf("\nDo you want to save the results to a file? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        FILE *fp;
        fp = fopen("results.txt", "w");

        fprintf(fp, "Principal: $%.2f\n", P);
        fprintf(fp, "Interest Rate: %.2f%%\n", r * 100);
        fprintf(fp, "Loan Term: %.2f years\n", n);
        fprintf(fp, "Monthly Payment: $%.2f\n", P * (r / 1200) * ((pow((1 + (r / 1200)), n * 12)) / (PI * (pow((1 + (r / 1200)), n * 12) - 1))));
        fprintf(fp, "Total Interest: $%.2f\n", t);

        fclose(fp);
        printf("\nResults saved to results.txt\n");
    }

    return 0;
}