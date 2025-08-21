//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char name[MAX_STRING_LENGTH];
    double principal;
    double interest_rate;
    int term_months;
} Mortgage;

Mortgage* create_mortgage(char* name, double principal, double interest_rate, int term_months) {
    Mortgage* mortgage = (Mortgage*) malloc(sizeof(Mortgage));
    strcpy(mortgage->name, name);
    mortgage->principal = principal;
    mortgage->interest_rate = interest_rate;
    mortgage->term_months = term_months;
    return mortgage;
}

double calculate_monthly_payment(double principal, double interest_rate, int term_months) {
    double monthly_interest_rate = interest_rate / 12.0;
    double term_years = term_months / 12.0;
    return (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -term_years));
}

void print_mortgage_summary(Mortgage* mortgage) {
    printf("Mortgage Summary:\n");
    printf("=================\n");
    printf("Name: %s\n", mortgage->name);
    printf("Principal: $%.2f\n", mortgage->principal);
    printf("Interest Rate: %.2f%%\n", mortgage->interest_rate * 100.0);
    printf("Term (months): %d\n", mortgage->term_months);
    printf("Monthly Payment: $%.2f\n", calculate_monthly_payment(mortgage->principal, mortgage->interest_rate, mortgage->term_months));
}

int main() {
    char name[MAX_STRING_LENGTH];
    double principal;
    double interest_rate;
    int term_months;

    printf("Welcome to the Medieval Mortgage Calculator!\n");
    printf("Please enter the following information:\n");

    printf("Name: ");
    scanf("%s", name);

    printf("Principal: ");
    scanf("%lf", &principal);

    printf("Interest Rate (%%): ");
    scanf("%lf", &interest_rate);

    printf("Term (months): ");
    scanf("%d", &term_months);

    Mortgage* mortgage = create_mortgage(name, principal, interest_rate, term_months);
    print_mortgage_summary(mortgage);

    free(mortgage);

    return 0;
}