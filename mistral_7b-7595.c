//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define LOAN_AMOUNT_MIN 1
#define LOAN_AMOUNT_MAX 1000000
#define INTEREST_RATE_MIN 0.01
#define INTEREST_RATE_MAX 0.5
#define YEARS_MIN 1
#define YEARS_MAX 50

int main(void) {
    double loan_amount, interest_rate, years, monthly_payment, temp;
    char input[100];

    printf("Welcome to Mortgage Calculator v1.0!\n");
    printf("Enter loan amount (min: %d, max: %d): ", LOAN_AMOUNT_MIN, LOAN_AMOUNT_MAX);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        sscanf(input, "%lf", &loan_amount);
        if (loan_amount < LOAN_AMOUNT_MIN || loan_amount > LOAN_AMOUNT_MAX) {
            printf("Invalid loan amount. Please try again.\n");
            goto error;
        }
    } else {
        printf("Invalid input. Please try again.\n");
        goto error;
    }

    printf("Enter interest rate (min: %g, max: %g): ", INTEREST_RATE_MIN, INTEREST_RATE_MAX);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        sscanf(input, "%lf%s", &interest_rate, input);
        interest_rate /= 100.0;
        if (interest_rate < INTEREST_RATE_MIN || interest_rate > INTEREST_RATE_MAX) {
            printf("Invalid interest rate. Please try again.\n");
            goto error;
        }
    } else {
        printf("Invalid input. Please try again.\n");
        goto error;
    }

    printf("Enter number of years to repay the loan (min: %d, max: %d): ", YEARS_MIN, YEARS_MAX);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        sscanf(input, "%d%s", &years, input);
        if (years < YEARS_MIN || years > YEARS_MAX) {
            printf("Invalid number of years. Please try again.\n");
            goto error;
        }
    } else {
        printf("Invalid input. Please try again.\n");
        goto error;
    }

    monthly_payment = loan_amount * pow(1 + interest_rate, years) * interest_rate / (1 - pow(1 + interest_rate, years));
    printf("Your monthly mortgage payment is: $%.2f\n", monthly_payment);

error:
    return 0;
}