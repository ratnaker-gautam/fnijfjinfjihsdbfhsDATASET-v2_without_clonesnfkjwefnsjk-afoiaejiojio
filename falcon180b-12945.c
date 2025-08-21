//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {

    double principal, interestRate, term, payment, totalInterest, totalPayment;
    int choice;

    printf("Welcome to the Mortgage Calculator\n\n");

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (in percentage): ");
    scanf("%lf", &interestRate);

    printf("Enter the term (in years): ");
    scanf("%lf", &term);

    payment = principal * (interestRate / 12) / (1 - pow(1 + (interestRate / 12), -term * 12));
    totalInterest = principal * interestRate * term / 12;
    totalPayment = principal + totalInterest;

    printf("\nMonthly Payment: $%.2lf\n", payment);
    printf("Total Interest: $%.2lf\n", totalInterest);
    printf("Total Payment: $%.2lf\n", totalPayment);

    printf("\nDo you want to save the results to a file? (y/n): ");
    scanf(" %c", &choice);

    if(choice == 'y' || choice == 'Y') {
        FILE *fp;
        fp = fopen("results.txt", "w");

        if(fp!= NULL) {
            fprintf(fp, "Principal Amount: $%.2lf\n", principal);
            fprintf(fp, "Interest Rate: %.2lf%%\n", interestRate);
            fprintf(fp, "Term: %.2lf Years\n", term);
            fprintf(fp, "Monthly Payment: $%.2lf\n", payment);
            fprintf(fp, "Total Interest: $%.2lf\n", totalInterest);
            fprintf(fp, "Total Payment: $%.2lf\n", totalPayment);

            fclose(fp);
            printf("\nResults saved to results.txt\n");
        }
        else {
            printf("\nUnable to save results\n");
        }
    }

    return 0;
}