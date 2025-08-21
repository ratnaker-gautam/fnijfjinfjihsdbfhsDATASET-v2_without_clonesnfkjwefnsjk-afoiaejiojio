//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_BILLS 10
#define BILL_AMOUNT 10

typedef struct bill {
    int id;
    int amount;
} Bill;

Bill bills[NUM_BILLS];

sem_t mutex;
sem_t bill_count;

void init_bills() {
    for (int i = 0; i < NUM_BILLS; i++) {
        bills[i].id = i + 1;
        bills[i].amount = BILL_AMOUNT;
    }
}

void print_bill(Bill bill) {
    printf("Bill ID: %d\nAmount: $%d\n", bill.id, bill.amount);
}

void *customer(void *arg) {
    int thread_id = (int) arg;
    for (int i = 0; i < 3; i++) {
        sem_wait(&mutex);
        sem_wait(&bill_count);
        Bill bill = bills[(thread_id - 1) % NUM_BILLS];
        bills[(thread_id - 1) % NUM_BILLS].amount -= BILL_AMOUNT;
        print_bill(bill);
        sem_post(&mutex);
        sem_post(&bill_count);
        sleep(1);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    init_bills();
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, customer, (void *) i);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}