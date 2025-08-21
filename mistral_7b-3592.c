//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    double principal;
    float interest_rate;
    int term_years;
} mortgage;

void error_handler(const char *msg) {
    printf("%s\n", msg);
    exit(EXIT_FAILURE);
}

void validate_input(mortgage *m) {
    if (m->principal <= 0.0) {
        error_handler("Invalid mortgage amount.\n");
    }

    if (m->interest_rate <= 0.0 || m->interest_rate > 1.0) {
        error_handler("Invalid interest rate.\n");
    }

    if (m->term_years <= 0) {
        error_handler("Invalid loan term.\n");
    }
}

double monthly_interest_rate(mortgage m) {
    return pow(1.0 + m.interest_rate / 100.0, 1.0 / 12.0);
}

int main() {
    mortgage user_input;

    printf("Enter mortgage amount: ");
    scanf("%lf", &user_input.principal);

    printf("Enter interest rate (%): ");
    scanf("%f", &user_input.interest_rate);

    printf("Enter loan term (years): ");
    scanf("%d", &user_input.term_years);

    validate_input(&user_input);

    mortgage calc_input = {user_input.principal, user_input.interest_rate, user_input.term_years};

    printf("\nCalculating mortgage payment...\n");

    double monthly_interest = monthly_interest_rate(calc_input);
    double monthly_payment = (calc_input.principal * monthly_interest) / (1 - pow(monthly_interest, calc_input.term_years * 12.0));

    printf("Monthly payment: $%.2f\n", monthly_payment);

    return EXIT_SUCCESS;
}