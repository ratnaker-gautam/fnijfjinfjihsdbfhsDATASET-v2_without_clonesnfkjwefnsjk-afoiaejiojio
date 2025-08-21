//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LEN 100
#define MIN_PRINCIPAL 1000
#define MIN_INTEREST 1.0
#define MAX_TERM 30

typedef struct {
    double principal;
    double annual_interest;
    int term;
} Mortgage;

void get_input(Mortgage *mortgage) {
    char str[MAX_LEN];
    int len;

    printf("Enter Principal: ");
    fgets(str, MAX_LEN, stdin);
    len = strlen(str);
    if (len > 1 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
    mortgage->principal = atof(str);

    if (mortgage->principal < MIN_PRINCIPAL) {
        printf("Principal must be at least %d\n", MIN_PRINCIPAL);
        exit(EXIT_FAILURE);
    }

    printf("Enter Annual Interest Rate: ");
    fgets(str, MAX_LEN, stdin);
    len = strlen(str);
    if (len > 1 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
    mortgage->annual_interest = atof(str);

    if (mortgage->annual_interest < MIN_INTEREST) {
        printf("Interest rate must be at least %f\n", MIN_INTEREST);
        exit(EXIT_FAILURE);
    }

    printf("Enter Loan Term (years): ");
    fgets(str, MAX_LEN, stdin);
    len = strlen(str);
    if (len > 1 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
    mortgage->term = atoi(str);

    if (mortgage->term > MAX_TERM) {
        printf("Loan term must be at most %d years\n", MAX_TERM);
        exit(EXIT_FAILURE);
    }
}

void calculate(Mortgage mortgage) {
    double monthly_interest = mortgage.annual_interest / 12.0;
    int months = mortgage.term * 12;
    double monthly_payment = pow(1 + monthly_interest, months) * mortgage.principal / (pow(1 + monthly_interest, months) - 1);

    printf("Monthly Payment: %.2f\n", monthly_payment);
}

int main() {
    Mortgage mortgage;

    get_input(&mortgage);
    calculate(mortgage);

    return EXIT_SUCCESS;
}