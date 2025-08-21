//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

pthread_t threads[NUM_THREADS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

struct vars {
    int loan_amount;
    int interest_rate;
    int loan_term;
};

void *thread_func(void *arg) {
    struct vars *vars = (struct vars *) arg;
    int monthly_payment = (vars->loan_amount * vars->interest_rate) / (12 * 100);
    int total_payments = vars->loan_term * 12;
    int total_interest = (total_payments * monthly_payment) - vars->loan_amount;

    pthread_mutex_lock(&mutex);
    printf("Loan Amount: $%d\n", vars->loan_amount);
    printf("Interest Rate: %d%%\n", vars->interest_rate);
    printf("Loan Term: %d years\n", vars->loan_term);
    printf("Monthly Payment: $%d\n", monthly_payment);
    printf("Total Payments: $%d\n", total_payments);
    printf("Total Interest: $%d\n", total_interest);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t thread_id;
    int i;
    struct vars vars[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        vars[i].loan_amount = 200000 + (i * 10000);
        vars[i].interest_rate = 4 + (i * 2);
        vars[i].loan_term = 30;

        pthread_create(&threads[i], NULL, thread_func, (void *)&vars[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}