//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_REPAYMENT_PERIOD 30

typedef struct {
    int id;
    int repayment_period;
    double principal;
    double interest_rate;
    double monthly_payment;
} mortgage_info_t;

void *calculate_mortgage(void *arg) {
    mortgage_info_t *mortgage_info = (mortgage_info_t *) arg;

    double monthly_interest_rate = mortgage_info->interest_rate / 1200.0;
    double total_payment = mortgage_info->monthly_payment * mortgage_info->repayment_period;
    double total_interest = total_payment - mortgage_info->principal;

    printf("ID: %d, Repayment Period: %d months, Principal: $%.2f, Interest Rate: %.2f%%\n",
           mortgage_info->id, mortgage_info->repayment_period, mortgage_info->principal, mortgage_info->interest_rate * 100);
    printf("Monthly Payment: $%.2f, Total Payment: $%.2f, Total Interest: $%.2f\n\n",
           mortgage_info->monthly_payment, total_payment, total_interest);

    return NULL;
}

int main() {
    int num_threads;
    printf("Enter the number of threads (1-10): ");
    scanf("%d", &num_threads);

    if (num_threads < 1 || num_threads > MAX_THREADS) {
        printf("Invalid number of threads.\n");
        return 1;
    }

    pthread_t threads[MAX_THREADS];
    mortgage_info_t mortgage_info[MAX_THREADS];

    for (int i = 0; i < num_threads; i++) {
        printf("Enter the mortgage details for thread %d:\n", i+1);
        printf("ID: ");
        scanf("%d", &mortgage_info[i].id);
        printf("Repayment Period (in months): ");
        scanf("%d", &mortgage_info[i].repayment_period);
        printf("Principal: ");
        scanf("%lf", &mortgage_info[i].principal);
        printf("Interest Rate (in percentage): ");
        scanf("%lf", &mortgage_info[i].interest_rate);

        mortgage_info[i].monthly_payment = mortgage_info[i].principal * mortgage_info[i].interest_rate /
            (1 - pow(1 + mortgage_info[i].interest_rate, -mortgage_info[i].repayment_period));

        if (pthread_create(&threads[i], NULL, calculate_mortgage, (void *) &mortgage_info[i])!= 0) {
            printf("Error creating thread.\n");
            return 1;
        }
    }

    for (int i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            printf("Error joining thread.\n");
            return 1;
        }
    }

    return 0;
}