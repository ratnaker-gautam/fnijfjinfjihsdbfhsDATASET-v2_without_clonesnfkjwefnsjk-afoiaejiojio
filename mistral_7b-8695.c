//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
    float principal;
    float annualInterestRate;
    int numberOfPayments;
} mortgage;

void calculateMortgagePayment(mortgage *m) {
    float monthlyInterestRate = m->annualInterestRate / 12.0;
    float monthlyPayment;
    float n = m->numberOfPayments;
    float p = m->principal;
    float r = monthlyInterestRate;

    if (r > 0.15 || r < 0.03) {
        printf("Invalid interest rate! Please input interest rate between 3%% and 15%%\n");
        exit(EXIT_FAILURE);
    }

    if (n <= 0) {
        printf("Invalid number of payments! Please input a positive number.\n");
        exit(EXIT_FAILURE);
    }

    if (p <= 0) {
        printf("Invalid principal! Please input a positive number.\n");
        exit(EXIT_FAILURE);
    }

    monthlyPayment = (p * r * pow(1 + r, n)) / (pow(1 + r, n) - 1);

    printf("Monthly payment: %.2f\n", monthlyPayment);
}

int main(int argc, char **argv) {
    mortgage myMortgage = {0};
    char input[5][10];
    float amount;
    int choice;

    if (argc != 4) {
        printf("Usage: %s <principal> <annualInterestRate> <numberOfPayments>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    sscanf(argv[1], "%f", &myMortgage.principal);
    sscanf(argv[2], "%f", &myMortgage.annualInterestRate);
    sscanf(argv[3], "%d", &myMortgage.numberOfPayments);

    calculateMortgagePayment(&myMortgage);

    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Calculate mortgage payment\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                calculateMortgagePayment(&myMortgage);
                break;
            case 2:
                free(argv[0]);
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid option! Try again.\n");
                break;
        }
    }

    return 0;
}