//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_YEARS 30
#define MIN_YEARS 1
#define MIN_DOWN_PAYMENT 0.1
#define INTEREST_RATE 0.05
#define PRINCIPAL 1000000
#define MONTHLY_PAYMENT 1000

struct mortgage_data {
    double principal;
    double interest_rate;
    double down_payment;
    double total_cost;
    double monthly_payment;
    int num_years;
    int years_left;
};

void print_mortgage_data(struct mortgage_data *data) {
    printf("Mortgage Details:\n");
    printf("Principal: %.2f\n", data->principal);
    printf("Interest Rate: %.2f\n", data->interest_rate);
    printf("Down Payment: %.2f\n", data->down_payment);
    printf("Total Cost: %.2f\n", data->total_cost);
    printf("Monthly Payment: %.2f\n", data->monthly_payment);
    printf("Years Left: %d\n", data->years_left);
}

int main() {
    struct mortgage_data data;
    data.principal = PRINCIPAL;
    data.interest_rate = INTEREST_RATE;
    data.down_payment = 0;
    data.total_cost = 0;
    data.monthly_payment = 0;
    data.num_years = MAX_YEARS;
    data.years_left = data.num_years;

    while (data.years_left > 0) {
        data.total_cost = data.principal + (data.principal * data.interest_rate);
        data.monthly_payment = (data.total_cost / (data.num_years * 12));
        data.years_left--;
        print_mortgage_data(&data);
    }

    return 0;
}