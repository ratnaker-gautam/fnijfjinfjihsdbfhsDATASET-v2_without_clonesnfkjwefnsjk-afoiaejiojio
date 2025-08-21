//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define _CRT_SECURE_NO_WARNINGS

typedef struct {
    char name[50];
    float income, down_payment, interest_rate, monthly_payment, total_payment;
} borrower;

void calculate_mortgage(borrower* borrower) {
    float principal, term, monthly_interest_rate;

    term = 30 * 12; // years to months
    monthly_interest_rate = pow(1 + borrower->interest_rate / 100.0 / 12.0, term);
    principal = borrower->down_payment;

    borrower->monthly_payment = principal * monthly_interest_rate * (borrower->interest_rate / 100.0 / 12.0) / (1 - pow(monthly_interest_rate, term));
    borrower->total_payment = borrower->monthly_payment * term;
}

void print_borrower(borrower borrower) {
    printf("\n---------\n");
    printf("Name: %s\n", borrower.name);
    printf("Monthly Payment: %.2f\n", borrower.monthly_payment);
    printf("Total Payment: %.2f\n", borrower.total_payment);
}

int main() {
    clock_t start = clock();

    borrower john_doe = {"John Doe", 50000.0, 10000.0, 5.5, 0.0};
    borrower jane_doe = {"Jane Doe", 60000.0, 20000.0, 4.5, 0.0};

    calculate_mortgage(&john_doe);
    calculate_mortgage(&jane_doe);

    printf("---------\n");
    printf("Mortgage Calculator:\n");
    printf("---------\n");

    print_borrower(john_doe);
    print_borrower(jane_doe);

    clock_t end = clock();
    float elapsed_time = (end - start) / CLOCKS_PER_SEC;

    printf("\nCalculation time: %.6f seconds\n", elapsed_time);

    return 0;
}