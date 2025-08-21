//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846
#define ASCII_SPACE ' '
#define ASCII_PERCENT '%'
#define ASCII_DOLLAR '$'

typedef struct {
    double principal;
    double annual_interest_rate;
    int loan_term_years;
} mortgage;

void print_mortgage_header(void) {
    printf("%s%s%s\n", "===================", ">", "====================");
    printf("%-50s%s\n", "Cyberpunk Mortgage Calculator", "V1.0");
    printf("%s%s%s\n", "===================", ">", "====================");
}

void print_mortgage_instructions(void) {
    printf("%s%s%s\n", " Enter loan principal: ", "(in dollars)", "");
    printf("%s%s%s\n", " Enter annual interest rate: ", "(as a percentage)", "");
    printf("%s%s%s\n", " Enter loan term (in years): ", "", "");
    printf("%s%s%s\n", " Press enter to calculate mortgage payment.", "", "");
}

mortgage parse_user_input(void) {
    mortgage input;
    double temp_input;

    printf("Principal: ");
    scanf("%lf", &input.principal);

    printf("Annual Interest Rate (%): ");
    scanf("%lf", &temp_input);
    input.annual_interest_rate = temp_input / 100;

    printf("Loan Term (years): ");
    scanf("%d", &input.loan_term_years);

    return input;
}

double calculate_monthly_payment(mortgage mortgage) {
    double monthly_interest_rate;
    int number_of_payments;

    monthly_interest_rate = mortgage.annual_interest_rate / 12;
    number_of_payments = mortgage.loan_term_years * 12;

    return mortgage.principal * monthly_interest_rate * pow(1 + monthly_interest_rate, number_of_payments) / (pow(1 + monthly_interest_rate, number_of_payments) - 1);
}

void print_mortgage_result(double monthly_payment) {
    printf("%s%s%s\n", " Monthly Payment: ", "$", "");
    printf("%s%lf%s\n", "", monthly_payment, "");
}

int main() {
    mortgage user_input;
    double monthly_payment;

    print_mortgage_header();
    print_mortgage_instructions();

    user_input = parse_user_input();
    monthly_payment = calculate_monthly_payment(user_input);

    print_mortgage_header();
    print_mortgage_result(monthly_payment);
    print_mortgage_header();

    return 0;
}