//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 100
#define MONTHS_IN_YEAR 12

typedef struct {
    double principal;
    double annual_interest_rate;
    int loan_term_years;
    int payments_per_year;
} mortgage;

void print_usage() {
    printf("Usage: \n");
    printf("mortgage_calculator.exe [principal] [annual_interest_rate] [loan_term_years] [payments_per_year]\n");
    printf("Example: \n");
    printf("mortgage_calculator.exe 200000 0.05 30 12\n");
}

int main(int argc, char *argv[]) {
    mortgage *mortgage_data;

    if (argc != 5) {
        print_usage();
        return 1;
    }

    mortgage_data = malloc(sizeof(mortgage));

    if (mortgage_data == NULL) {
        fprintf(stderr, "Failed to allocate memory for mortgage data.\n");
        return 1;
    }

    mortgage_data->principal = atof(argv[1]);
    mortgage_data->annual_interest_rate = atof(argv[2]);
    mortgage_data->loan_term_years = atoi(argv[3]);
    mortgage_data->payments_per_year = atoi(argv[4]);

    printf("Mortgage Calculator Results:\n\n");
    printf("Principal: %.2f\n", mortgage_data->principal);
    printf("Annual Interest Rate: %.2f %%\n", mortgage_data->annual_interest_rate * 100);
    printf("Loan Term (Years): %d\n", mortgage_data->loan_term_years);
    printf("Payments per Year: %d\n", mortgage_data->payments_per_year);

    calculate_mortgage_payment(mortgage_data);

    free(mortgage_data);

    return 0;
}

void calculate_mortgage_payment(mortgage *mortgage) {
    double monthly_interest_rate, monthly_payment, total_payment, total_interest, total_principal;
    int loan_term_months = mortgage->loan_term_years * MONTHS_IN_YEAR;

    monthly_interest_rate = mortgage->annual_interest_rate / MONTHS_IN_YEAR;

    total_payment = mortgage->principal * (monthly_interest_rate * pow(1 + monthly_interest_rate, loan_term_months) / (pow(1 + monthly_interest_rate, loan_term_months) - 1));

    total_interest = total_payment * loan_term_months * monthly_interest_rate;

    monthly_payment = total_payment / mortgage->payments_per_year;

    printf("Monthly Payment: %.2f\n", monthly_payment);
    printf("Total Payment: %.2f\n", total_payment);
    printf("Total Interest: %.2f\n", total_interest);
}