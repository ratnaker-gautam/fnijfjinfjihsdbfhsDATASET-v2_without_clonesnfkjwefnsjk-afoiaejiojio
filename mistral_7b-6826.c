//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_MONTHS 300
#define MIN_PRINCIPAL 1000
#define MIN_ANNUAL_INTEREST_RATE 1.0
#define MAX_ANNUAL_INTEREST_RATE 15.0

typedef struct {
    float principal;
    float annual_interest_rate;
    int num_months;
} MortgageData;

void print_usage(void) {
    printf("Usage: mortgage_calculator <principal> <annual_interest_rate> <number_of_months>\n");
    printf("Example: mortgage_calculator 200000 4.5 360\n");
    exit(1);
}

MortgageData parse_args(int argc, char* argv[]) {
    MortgageData data;
    if (argc != 4) {
        print_usage();
    }

    data.principal = atof(argv[1]);
    if (data.principal < MIN_PRINCIPAL) {
        printf("Error: Principal must be greater than %d\n", MIN_PRINCIPAL);
        print_usage();
    }

    data.annual_interest_rate = atof(argv[2]);
    if (data.annual_interest_rate < MIN_ANNUAL_INTEREST_RATE || data.annual_interest_rate > MAX_ANNUAL_INTEREST_RATE) {
        printf("Error: Annual Interest Rate must be between %f and %f\n", MIN_ANNUAL_INTEREST_RATE, MAX_ANNUAL_INTEREST_RATE);
        print_usage();
    }

    data.num_months = atoi(argv[3]);
    if (data.num_months <= 0 || data.num_months > MAX_MONTHS) {
        printf("Error: Number of Months must be greater than 0 and less than or equal to %d\n", MAX_MONTHS);
        print_usage();
    }

    return data;
}

float calculate_mortgage_payment(MortgageData data) {
    float r, M;
    r = data.annual_interest_rate / 12.0;
    M = data.principal * (r / 12) * (pow(1 + r / 12, data.num_months) / pow(1 + r / 12, data.num_months) - 1);
    return M;
}

int main(int argc, char* argv[]) {
    MortgageData data;
    float mortgage_payment;

    data = parse_args(argc, argv);
    mortgage_payment = calculate_mortgage_payment(data);

    printf("Monthly Mortgage Payment: $%.2f\n", mortgage_payment);

    return 0;
}