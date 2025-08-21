//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MAX_MONTHS 30
#define MAX_NAME_LENGTH 50

typedef struct mortgage {
    char name[MAX_NAME_LENGTH];
    double loan_amount;
    double interest_rate;
    int term_years;
    int term_months;
    int remaining_payments;
    double monthly_payment;
} mortgage;

void print_mortgage_info(mortgage mortgage) {
    printf("\nMortgage Information:\n");
    printf("Name: %s\n", mortgage.name);
    printf("Loan Amount: $%.2f\n", mortgage.loan_amount);
    printf("Interest Rate: %.2f%%\n", mortgage.interest_rate * 100);
    printf("Term (Years): %d\n", mortgage.term_years);
    printf("Term (Months): %d\n", mortgage.term_months);
    mortgage.remaining_payments = mortgage.term_months * 12;
    mortgage.monthly_payment = mortgage.loan_amount * (pow((1 + mortgage.interest_rate / 12), mortgage.remaining_payments) / pow(pow((1 + mortgage.interest_rate / 12), mortgage.remaining_payments) + 1, mortgage.remaining_payments));
    printf("Monthly Payment: $%.2f\n", mortgage.monthly_payment);
}

int main() {
    mortgage my_mortgage;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Enter your name: ");
    scanf("%s", my_mortgage.name);

    printf("Enter the loan amount: $");
    scanf("%lf", &my_mortgage.loan_amount);

    printf("Enter the annual interest rate: %%");
    scanf("%f", &my_mortgage.interest_rate);

    printf("Enter the term (years): ");
    scanf("%d", &my_mortgage.term_years);

    printf("Enter the term (months): ");
    scanf("%d", &my_mortgage.term_months);

    my_mortgage.term_months += my_mortgage.term_years * 12;

    print_mortgage_info(my_mortgage);

    printf("\nDo you want to calculate another mortgage? (1 - Yes, 0 - No): ");
    scanf("%d", &choice);

    if (choice == 1) {
        mortgage new_mortgage;
        main();
    }

    return 0;
}