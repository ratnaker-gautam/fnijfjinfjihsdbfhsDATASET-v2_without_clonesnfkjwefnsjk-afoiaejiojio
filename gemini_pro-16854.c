//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MONTHS_PER_YEAR 12

struct InputData {
    double principal;
    double interest;
    int years;
    int extra_payments;
};

double calculate_monthly_interest(double interest_rate) {
    return interest_rate / (MONTHS_PER_YEAR * 100);
}

double calculate_monthly_payment(struct InputData input) {
    double monthly_interest = calculate_monthly_interest(input.interest);
    int total_payments = input.years * MONTHS_PER_YEAR + input.extra_payments;
    double numerator = input.principal * monthly_interest;
    double denominator = 1 - pow((1 + monthly_interest), -total_payments);
    return numerator / denominator;
}

void print_results(double monthly_payment, struct InputData input) {
    printf("Principal: $%.2f\n", input.principal);
    printf("Interest Rate: %.2f%%\n", input.interest);
    printf("Years: %d\n", input.years);
    printf("Extra Payments: %d\n", input.extra_payments);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
}

int main() {
    struct InputData input;

    printf("Enter the principal amount: ");
    scanf("%lf", &input.principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &input.interest);

    printf("Enter the loan term in years: ");
    scanf("%d", &input.years);

    printf("Enter the number of extra payments per year: ");
    scanf("%d", &input.extra_payments);

    double monthly_payment = calculate_monthly_payment(input);

    print_results(monthly_payment, input);

    return 0;
}