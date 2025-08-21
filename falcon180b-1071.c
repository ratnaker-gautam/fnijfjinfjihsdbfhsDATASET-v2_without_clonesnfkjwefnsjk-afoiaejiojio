//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_PAGES 100

sem_t mutex;
int page[MAX_PAGES];
int reader_count = 0;
int writer_count = 0;

void init() {
    int i;

    for (i = 0; i < MAX_PAGES; i++) {
        page[i] = 0;
    }

    sem_init(&mutex, 0, 1);
}

void reader(int id) {
    int page_num;
    int sum = 0;

    printf("Reader %d started\n", id);
    fflush(stdout);

    while (1) {
        sem_wait(&mutex);
        reader_count++;

        if (writer_count == 0) {
            printf("Reader %d is reading page %d\n", id, page_num);
            sum += page[page_num];
            printf("Reader %d finished reading page %d\n", id, page_num);
            fflush(stdout);

            sem_post(&mutex);
            break;
        } else {
            printf("Reader %d is waiting\n", id);
            fflush(stdout);
            sem_post(&mutex);

            sleep(1);
        }
    }

    printf("Reader %d finished. Sum: %d\n", id, sum);
    fflush(stdout);
}

void writer(int id) {
    int page_num;
    int value;

    printf("Writer %d started\n", id);
    fflush(stdout);

    while (1) {
        sem_wait(&mutex);
        writer_count++;

        if (reader_count == 0) {
            printf("Writer %d is writing to page %d\n", id, page_num);
            value = rand() % 100;
            page[page_num] = value;
            printf("Writer %d finished writing to page %d\n", id, page_num);
            fflush(stdout);

            sem_post(&mutex);
            break;
        } else {
            printf("Writer %d is waiting\n", id);
            fflush(stdout);
            sem_post(&mutex);

            sleep(1);
        }
    }

    printf("Writer %d finished.\n", id);
    fflush(stdout);
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    init();

    for (i = 0; i < MAX_THREADS; i++) {
        if (i % 2 == 0) {
            pthread_create(&threads[i], NULL, reader, (void *)i);
        } else {
            pthread_create(&threads[i], NULL, writer, (void *)i);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}