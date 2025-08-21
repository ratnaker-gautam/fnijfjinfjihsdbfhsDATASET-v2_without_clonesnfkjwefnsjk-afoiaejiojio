//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 3
#define MAX_AMOUNT 1000000

int mortgage_amount = 0;
int num_years = 0;
int interest_rate = 0;
int monthly_payment = 0;

struct vars {
    int thread_id;
    int start;
    int end;
};

void *thread_func(void *param) {
    struct vars *vars = (struct vars *)param;
    int thread_id = vars->thread_id;
    int start = vars->start;
    int end = vars->end;

    for (int i = start; i <= end; i++) {
        mortgage_amount += i;
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct vars vars[NUM_THREADS];

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        vars[i].thread_id = i;
        vars[i].start = (MAX_AMOUNT / NUM_THREADS) * i;
        vars[i].end = (i == NUM_THREADS - 1)? MAX_AMOUNT : (MAX_AMOUNT / NUM_THREADS) * (i + 1);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &vars[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Mortgage amount: $%d\n", mortgage_amount);

    return 0;
}