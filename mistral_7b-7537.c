//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define EPSILON 0.0001
#define INPUT_FILE "mortgage.in"
#define OUTPUT_FILE "mortgage.out"

typedef struct {
    double principal;
    double annual_interest_rate;
    int loan_term_years;
} mortgage;

void read_input(FILE *input_file, mortgage *mortgage) {
    fscanf(input_file, "%lf %lf %d", &mortgage->principal, &mortgage->annual_interest_rate, &mortgage->loan_term_years);
}

void calculate_monthly_payment(mortgage mortgage, double *monthly_payment) {
    double monthly_interest_rate = mortgage.annual_interest_rate / 12.0;
    int loan_term_months = mortgage.loan_term_years * 12;

    *monthly_payment = mortgage.principal * monthly_interest_rate * pow(1 + monthly_interest_rate, loan_term_months) / (pow(1 + monthly_interest_rate, loan_term_months) - 1);
}

void print_output(mortgage mortgage, double monthly_payment) {
    double total_payment = monthly_payment * mortgage.loan_term_years * 12;
    printf("MORTGAGE CALCULATOR\n");
    printf("Principal: %.2f\n", mortgage.principal);
    printf("Annual interest rate: %.2f%%\n", mortgage.annual_interest_rate);
    printf("Loan term: %d years (%d months)\n", mortgage.loan_term_years, mortgage.loan_term_years * 12);
    printf("Monthly payment: %.2f\n", monthly_payment);
    printf("Total payment: %.2f\n", total_payment);
}

int main() {
    mortgage mortgage;
    double monthly_payment;

    FILE *input_file = fopen(INPUT_FILE, "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    read_input(input_file, &mortgage);
    fclose(input_file);

    calculate_monthly_payment(mortgage, &monthly_payment);

    FILE *output_file = fopen(OUTPUT_FILE, "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        exit(EXIT_FAILURE);
    }

    print_output(mortgage, monthly_payment);
    fclose(output_file);

    return EXIT_SUCCESS;
}