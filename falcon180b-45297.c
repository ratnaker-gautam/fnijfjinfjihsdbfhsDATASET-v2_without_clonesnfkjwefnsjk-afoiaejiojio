//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_THREADS 10
#define MAX_MORTGAGES 100

typedef struct {
    int id;
    double amount;
    int years;
    double rate;
    double payment;
} Mortgage;

Mortgage mortgages[MAX_MORTGAGES];
int num_mortgages = 0;

void *calculate_payment(void *arg) {
    int i = *(int *) arg;
    Mortgage *mortgage = &mortgages[i];

    mortgage->payment = mortgage->amount * mortgage->rate / (1 - pow(1 + mortgage->rate, -mortgage->years * 12));

    pthread_exit(0);
}

int main() {
    int choice, i;
    double amount, years, rate;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the amount of the mortgage: ");
    scanf("%lf", &amount);
    printf("Please enter the number of years for the mortgage: ");
    scanf("%d", &years);
    printf("Please enter the interest rate for the mortgage: ");
    scanf("%lf", &rate);

    mortgages[num_mortgages] = (Mortgage) {.id = num_mortgages,.amount = amount,.years = years,.rate = rate };
    num_mortgages++;

    printf("Calculating payment...\n");

    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    for (i = 0; i < num_mortgages; i++) {
        int rc = pthread_create(&threads[i], NULL, calculate_payment, &i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
        thread_ids[i] = i;
    }

    for (i = 0; i < num_mortgages; i++) {
        int rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("Payment calculated successfully!\n");

    return 0;
}