//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    double balance;
    double interest_rate;
    double monthly_payment;
    int term;
} Mortgage;

void init_mortgage(Mortgage* mortgage) {
    mortgage->balance = 0.0;
    mortgage->interest_rate = 0.0;
    mortgage->monthly_payment = 0.0;
    mortgage->term = 0;
}

void print_mortgage(Mortgage* mortgage) {
    printf("Name: %s\n", mortgage->name);
    printf("Balance: $%.2f\n", mortgage->balance);
    printf("Interest Rate: %.2f%%\n", mortgage->interest_rate * 100.0);
    printf("Monthly Payment: $%.2f\n", mortgage->monthly_payment);
    printf("Term: %d months\n", mortgage->term);
}

double calculate_monthly_payment(double balance, double interest_rate, int term) {
    double monthly_interest_rate = interest_rate / 1200.0;
    double divisor = pow(1 + monthly_interest_rate, term) - 1;
    double monthly_payment = balance * monthly_interest_rate * divisor;
    return monthly_payment;
}

int main() {
    Mortgage mortgage;
    init_mortgage(&mortgage);

    printf("Enter Name: ");
    scanf("%s", mortgage.name);

    printf("Enter Balance: ");
    scanf("%lf", &mortgage.balance);

    printf("Enter Interest Rate: ");
    scanf("%lf", &mortgage.interest_rate);

    printf("Enter Term (in months): ");
    scanf("%d", &mortgage.term);

    mortgage.monthly_payment = calculate_monthly_payment(mortgage.balance, mortgage.interest_rate, mortgage.term);

    printf("\nMortgage Summary:\n");
    print_mortgage(&mortgage);

    return 0;
}