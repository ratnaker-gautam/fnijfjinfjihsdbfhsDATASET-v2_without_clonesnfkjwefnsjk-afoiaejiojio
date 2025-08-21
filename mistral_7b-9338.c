//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MONTHS_PER_YEAR 12
#define PRINT_ERROR 1

typedef struct {
    double principal;
    double annual_rate;
    int years;
} mortgage_data_t;

double calculate_monthly_payment(mortgage_data_t mortgage_data) {
    double monthly_rate = mortgage_data.annual_rate / MONTHS_PER_YEAR;
    double num_payments = mortgage_data.years * MONTHS_PER_YEAR;
    double monthly_payment = pow(1 + (double) 0.01 * monthly_rate, num_payments) * mortgage_data.principal * monthly_rate / (pow(1 + (double) 0.01 * monthly_rate, num_payments) - 1);
    return monthly_payment;
}

void print_error_and_exit(char *message) {
    if (PRINT_ERROR) {
        fprintf(stderr, "%s\n", message);
        exit(EXIT_FAILURE);
    }
}

int main() {
    mortgage_data_t mortgage_data;
    double monthly_payment;
    double total_interest;

    printf("Enter the loan amount: ");
    scanf("%lf", &mortgage_data.principal);

    printf("Enter the annual interest rate: ");
    scanf("%lf", &mortgage_data.annual_rate);
    mortgage_data.annual_rate /= 100.0;

    printf("Enter the loan term in years: ");
    scanf("%d", &mortgage_data.years);

    if (mortgage_data.principal <= 0 || mortgage_data.annual_rate <= 0 || mortgage_data.years <= 0) {
        print_error_and_exit("Invalid input. All fields must be positive numbers.");
    }

    monthly_payment = calculate_monthly_payment(mortgage_data);
    total_interest = monthly_payment * mortgage_data.years * MONTHS_PER_YEAR - mortgage_data.principal;

    printf("\nMonthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest Paid: $%.2f\n", total_interest);

    return EXIT_SUCCESS;
}