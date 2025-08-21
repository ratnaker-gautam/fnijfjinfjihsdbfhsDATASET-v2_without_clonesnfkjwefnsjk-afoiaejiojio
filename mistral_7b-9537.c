//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define MIN_PRINCIPAL 1
#define MIN_RATE 0.01
#define MIN_YEARS 1
#define MAX_YEARS 30
#define MAX_ERRORS 3

typedef struct {
    double principal;
    double annual_rate;
    int years;
    int errors;
} mortgage_t;

void parse_input(char *line, mortgage_t *mortgage) {
    int i = 0;
    char *token;

    mortgage->principal = 0;
    mortgage->annual_rate = 0;
    mortgage->years = 0;
    mortgage->errors = 0;

    token = strtok(line, " \t");
    while (token != NULL && mortgage->errors < MAX_ERRORS) {
        switch (i++) {
            case 0:
                mortgage->principal = atof(token);
                if (mortgage->principal < MIN_PRINCIPAL) {
                    mortgage->errors++;
                    printf("Error: Principal must be greater than or equal to %d\n", MIN_PRINCIPAL);
                    return;
                }
                break;
            case 1:
                mortgage->annual_rate = atof(token);
                if (mortgage->annual_rate < MIN_RATE) {
                    mortgage->errors++;
                    printf("Error: Annual rate must be greater than or equal to %f\n", MIN_RATE);
                    return;
                }
                break;
            case 2:
                mortgage->years = atoi(token);
                if (mortgage->years < MIN_YEARS || mortgage->years > MAX_YEARS) {
                    mortgage->errors++;
                    printf("Error: Years must be between %d and %d\n", MIN_YEARS, MAX_YEARS);
                    return;
                }
                break;
            default:
                mortgage->errors++;
                printf("Error: Invalid input\n");
                return;
        }

        token = strtok(NULL, " \t");
    }
}

void calculate_mortgage(mortgage_t *mortgage) {
    double monthly_rate, monthly_payment, total_payment;

    monthly_rate = mortgage->annual_rate / 12.0;
    total_payment = mortgage->principal * (pow(1 + monthly_rate, mortgage->years * 12.0) / pow(1 + monthly_rate, mortgage->years * 12.0) - 1);
    monthly_payment = total_payment / (mortgage->years * 12.0);

    printf("Monthly payment: %.2f\n", monthly_payment);
}

int main(int argc, char *argv[]) {
    mortgage_t mortgage;
    char line[MAX_INPUT_SIZE];

    if (argc > 1) {
        strcpy(line, argv[1]);
    } else {
        printf("Usage: %s <principal annual_rate years>\n", argv[0]);
        return 1;
    }

    parse_input(line, &mortgage);
    if (mortgage.errors > 0) {
        return 1;
    }

    calculate_mortgage(&mortgage);

    return 0;
}