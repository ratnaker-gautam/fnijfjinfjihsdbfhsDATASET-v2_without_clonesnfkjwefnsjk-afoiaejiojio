//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_LOAN_AMOUNT 1000000
#define MAX_LOAN_TERM 30
#define MAX_INTEREST_RATE 10

typedef struct {
    int id;
    double loan_amount;
    double loan_term;
    double interest_rate;
    double monthly_payment;
} Loan;

void *calculate_monthly_payment(void *data) {
    Loan *loan = (Loan *) data;
    double monthly_interest_rate = (loan->interest_rate / 100) / 12;
    double num_months = loan->loan_term * 12;
    double monthly_payment = (loan->loan_amount * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -num_months));
    loan->monthly_payment = monthly_payment;
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    Loan loans[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        loans[i].id = i + 1;
        loans[i].loan_amount = MAX_LOAN_AMOUNT / NUM_THREADS * i + 1;
        loans[i].loan_term = MAX_LOAN_TERM / NUM_THREADS * i + 1;
        loans[i].interest_rate = MAX_INTEREST_RATE / NUM_THREADS * i + 1;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, calculate_monthly_payment, &loans[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        printf("Loan %d:\n", loans[i].id);
        printf("Loan Amount: $%.2f\n", loans[i].loan_amount);
        printf("Loan Term: %d years\n", loans[i].loan_term);
        printf("Interest Rate: %.2f%%\n", loans[i].interest_rate * 100);
        printf("Monthly Payment: $%.2f\n\n", loans[i].monthly_payment);
    }

    return 0;
}