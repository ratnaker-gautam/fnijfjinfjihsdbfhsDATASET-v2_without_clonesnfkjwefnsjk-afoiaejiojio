//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_CHAR 255
#define MONTHS_IN_YEAR 12

typedef struct {
    double principal;
    double annual_interest_rate;
    double loan_term_years;
} mortgage;

void print_error_and_exit(char *message) {
    printf("%s\n", message);
    exit(EXIT_FAILURE);
}

int main(int argc, char **argv) {
    mortgage mortgage_input;
    char input_line[MAX_CHAR];
    char *token;
    int fields_count;

    if (argc != 4) {
        print_error_and_exit("Usage: ./mortgage_calculator <principal> <annual_interest_rate> <loan_term_years>");
    }

    strcpy(input_line, argv[1]);
    sscanf(input_line, "%lf", &mortgage_input.principal);

    strcpy(input_line, argv[2]);
    sscanf(input_line, "%f %c", &mortgage_input.annual_interest_rate, &token);

    strcpy(input_line, argv[3]);
    sscanf(input_line, "%d %c", &fields_count, &token);

    if (fields_count != 1) {
        print_error_and_exit("Invalid loan_term_years argument.");
    }

    mortgage_input.loan_term_years = atof(argv[3]);

    if (mortgage_input.principal <= 0 || mortgage_input.annual_interest_rate <= 0 || mortgage_input.loan_term_years <= 0) {
        print_error_and_exit("Invalid input values. All must be greater than zero.");
    }

    double monthly_interest_rate = mortgage_input.annual_interest_rate / MONTHS_IN_YEAR;
    int months = mortgage_input.loan_term_years * MONTHS_IN_YEAR;

    double monthly_payment = pow(1 + monthly_interest_rate, months) * mortgage_input.principal * monthly_interest_rate / (pow(1 + monthly_interest_rate, months) - 1);

    printf("Monthly payment: %.2f\n", monthly_payment);

    return EXIT_SUCCESS;
}