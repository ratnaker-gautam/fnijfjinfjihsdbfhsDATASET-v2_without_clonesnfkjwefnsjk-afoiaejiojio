//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: introspective
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<semaphore.h>
#include<time.h>

#define MAX 5

int count = 0;

sem_t mutex;
sem_t full, empty;

void init_sema(sem_t *s) {
    sem_init(s, 0, 1);
}

void P(sem_t *s) {
    sem_wait(s);
}

void V(sem_t *s) {
    sem_post(s);
}

void producer(void *arg) {
    int i = *(int *) arg;
    printf("Producer %d started\n", i);
    for(int j=0; j<10; j++) {
        P(&empty);
        P(&mutex);
        count++;
        printf("Producer %d produced %d\n", i, count);
        V(&mutex);
        V(&full);
        sleep(1);
    }
    printf("Producer %d ended\n", i);
}

void consumer(void *arg) {
    int i = *(int *) arg;
    printf("Consumer %d started\n", i);
    for(int j=0; j<10; j++) {
        P(&full);
        P(&mutex);
        count--;
        printf("Consumer %d consumed %d\n", i, count);
        V(&mutex);
        V(&empty);
        sleep(2);
    }
    printf("Consumer %d ended\n", i);
}

int main() {
    pthread_t thread_id[2];
    int i;

    init_sema(&mutex);
    init_sema(&full);
    init_sema(&empty);

    for(i=0; i<2; i++) {
        pthread_create(&thread_id[i], NULL, (i%2? producer : consumer), (void *) &i);
    }

    for(i=0; i<2; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}