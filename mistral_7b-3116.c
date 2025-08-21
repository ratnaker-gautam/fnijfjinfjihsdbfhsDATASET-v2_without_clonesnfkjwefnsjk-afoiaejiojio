//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LEN 100

int main(int argc, char *argv[]) {
    double principal, interest_rate, years, monthly_payment, total_payment;
    char command[MAX_LEN];
    int loop = 1;

    printf("Welcome to Mortgage Calculator v1.0 by Ken Thompson!\n");

    while (loop) {
        printf("Enter command (P)rincipal, (I)nterest_rate, (Y)ears, (C)alculate, or (Q)uit: ");
        scanf("%s", command);

        switch (*command) {
            case 'P':
                printf("Enter the loan principal: ");
                scanf("%lf", &principal);
                break;

            case 'I':
                printf("Enter the annual interest rate: ");
                scanf("%lf", &interest_rate);
                interest_rate /= 100.0;
                break;

            case 'Y':
                printf("Enter the number of years: ");
                scanf("%lf", &years);
                years *= 12;
                break;

            case 'C':
                monthly_payment = principal * pow(1 + interest_rate, years) / (pow(1 + interest_rate, years) - 1);
                total_payment = monthly_payment * years;

                printf("Monthly payment: $%.2f\n", monthly_payment);
                printf("Total payment: $%.2f\n", total_payment);
                break;

            case 'Q':
                loop = 0;
                printf("Goodbye!\n");
                break;

            default:
                printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}