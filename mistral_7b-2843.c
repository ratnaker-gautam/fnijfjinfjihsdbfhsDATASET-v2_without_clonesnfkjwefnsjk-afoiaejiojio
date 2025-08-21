//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NAME_LENGTH 50
#define MIN_PRINCIPAL 1000
#define MIN_INTEREST_RATE 1.0
#define MAX_TERM_YEARS 30

struct borrower {
    char name[MAX_NAME_LENGTH];
    double principal;
    double annual_interest_rate;
    int term_years;
};

void get_input(struct borrower *borrower) {
    printf("Enter your name: ");
    fgets(borrower->name, MAX_NAME_LENGTH, stdin);
    borrower->name[strcspn(borrower->name, "\n")] = '\0';

    printf("Enter loan principal ($%d or more): $", MIN_PRINCIPAL);
    scanf("%lf", &borrower->principal);

    printf("Enter annual interest rate (%%): ");
    scanf("%lf", &borrower->annual_interest_rate);
    borrower->annual_interest_rate /= 100.0;

    printf("Enter term in years (up to %d): ", MAX_TERM_YEARS);
    scanf("%d", &borrower->term_years);
}

void display_results(const struct borrower *borrower) {
    const double monthly_interest_rate = borrower->annual_interest_rate / 12.0;
    const double monthly_payment = pow(1 + monthly_interest_rate, borrower->term_years) * borrower->principal * monthly_interest_rate / (pow(1 + monthly_interest_rate, borrower->term_years) - 1);

    printf("\nName: %s\n", borrower->name);
    printf("Loan amount: $%.2f\n", borrower->principal);
    printf("Annual interest rate: %%.2f%%\n", borrower->annual_interest_rate * 100.0);
    printf("Term (years): %d\n", borrower->term_years);
    printf("Monthly payment: $%.2f\n", monthly_payment);
}

int main() {
    struct borrower borrower;

    get_input(&borrower);
    display_results(&borrower);

    return 0;
}