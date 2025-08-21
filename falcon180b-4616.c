//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_PRODUCTS 100

typedef struct {
    int id;
    char name[20];
    int price;
} Product;

Product products[MAX_PRODUCTS];

sem_t mutex;

void init_products() {
    int i;

    for (i = 0; i < MAX_PRODUCTS; i++) {
        products[i].id = i + 1;
        sprintf(products[i].name, "Product %d", i + 1);
        products[i].price = rand() % 100;
    }
}

void print_products() {
    int i;

    for (i = 0; i < MAX_PRODUCTS; i++) {
        printf("%d. %s - $%d\n", products[i].id, products[i].name, products[i].price);
    }
}

void *thread_function(void *arg) {
    int thread_id = *(int *) arg;
    int i;

    for (i = 0; i < 10; i++) {
        sem_wait(&mutex);

        printf("Thread %d is viewing products...\n", thread_id);
        print_products();

        sem_post(&mutex);

        sleep(1);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    srand(time(NULL));
    init_products();

    sem_init(&mutex, 0, 1);

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}