//Falcon-180B DATASET v1.0 Category: Data mining ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_ITEMS 100
#define NUM_BUCKETS 10
#define NUM_THREADS 4

typedef struct item {
    int key;
    int value;
} Item;

typedef struct bucket {
    Item items[MAX_ITEMS];
    int count;
} Bucket;

typedef struct thread_data {
    int thread_id;
    Bucket *bucket;
} ThreadData;

Bucket buckets[NUM_BUCKETS];
pthread_t threads[NUM_THREADS];
sem_t mutex;

void init_bucket(Bucket *bucket) {
    bucket->count = 0;
}

int get_bucket_index(int key) {
    return key % NUM_BUCKETS;
}

void *thread_function(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int i, j, count = 0;
    Item item;

    srand(time(NULL) + data->thread_id);

    for (i = 0; i < 100; i++) {
        item.key = rand() % MAX_ITEMS;
        item.value = rand() % MAX_ITEMS;

        sem_wait(&mutex);
        j = get_bucket_index(item.key);
        buckets[j].items[count++] = item;
        buckets[j].count++;
        sem_post(&mutex);
    }

    return NULL;
}

int main() {
    int i, j;

    sem_init(&mutex, 0, 1);

    for (i = 0; i < NUM_BUCKETS; i++) {
        init_bucket(&buckets[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        ThreadData data;
        data.thread_id = i;
        data.bucket = &buckets[i];
        pthread_create(&threads[i], NULL, thread_function, &data);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_BUCKETS; i++) {
        printf("Bucket %d:\n", i);
        for (j = 0; j < buckets[i].count; j++) {
            printf("(%d, %d)\n", buckets[i].items[j].key, buckets[i].items[j].value);
        }
    }

    return 0;
}