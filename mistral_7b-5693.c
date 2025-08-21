//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define _CRT_SECURE_NO_WARNINGS

typedef struct {
    char name[30];
    double principal, interestRate, payment;
    int years, months;
} Mortgage;

void snooze(int seconds) {
    clock_t pause;
    pause = clock() + seconds * CLOCKS_PER_SEC;
    while (pause > clock()) {}
}

void mortgageCalc(Mortgage* mort) {
    mort->payment = mort->principal * pow(1 + mort->interestRate / 1200, mort->years * 12 + mort->months) / (pow(1 + mort->interestRate / 1200, mort->years * 12 + mort->months) - 1);
}

void getUserInput(Mortgage* mort) {
    printf("Enter your name: ");
    scanf("%s", mort->name);
    printf("Enter the loan principal: ");
    scanf("%lf", &mort->principal);
    printf("Enter the annual interest rate (as a decimal): ");
    scanf("%lf", &mort->interestRate);
    printf("Enter the loan term in years: ");
    scanf("%d", &mort->years);
    printf("Enter the number of months past the first payment: ");
    scanf("%d", &mort->months);
    mortgageCalc(mort);
}

int main() {
    Mortgage userMortgage;
    char* userName;

    printf("\n*****************************************************\n");
    printf("*                                                   *\n");
    printf("* Welcome to the Mortgage Calculator v1.0!          *\n");
    printf("*                                                   *\n");
    printf("*****************************************************\n");
    snooze(1);

    getUserInput(&userMortgage);

    printf("\n\nName: %s\n", userMortgage.name);
    printf("Principal: $%.2lf\n", userMortgage.principal);
    printf("Interest rate: %.2f%%\n", userMortgage.interestRate * 100);
    printf("Term: %d years and %d months\n", userMortgage.years, userMortgage.months);
    printf("Monthly payment: $%.2lf\n", userMortgage.payment);

    printf("\nPress any key to exit...");
    getchar();
    return 0;
}