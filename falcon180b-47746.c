//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define NUM_THREADS 4

typedef struct {
    int id;
    double principal;
    double interest;
    double term;
    double payment;
} thread_data_t;

void *calculate_payment(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    double monthly_rate = data->interest / 1200;
    double term_in_months = data->term * 12;
    double payment = (data->principal * monthly_rate) / (1 - pow(1 + monthly_rate, -term_in_months));
    data->payment = payment;
    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i, rc;

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].principal = 100000;
        data[i].interest = 5.5;
        data[i].term = 30;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, calculate_payment, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d payment: $%.2f\n", data[i].id, data[i].payment);
    }

    return 0;
}