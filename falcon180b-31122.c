//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>
#include <pthread.h>
#include <semaphore.h>

#define DATA_SIZE 1024
#define NUM_THREADS 4
#define DATA_FILE "data.txt"

char data[DATA_SIZE];
pthread_t threads[NUM_THREADS];
sem_t sem;

void *writer(void *arg) {
    int i;
    for (i = 0; i < DATA_SIZE; i++) {
        data[i] = 'a' + ((int)arg % 26);
    }
    return NULL;
}

void *reader(void *arg) {
    int i;
    for (i = 0; i < DATA_SIZE; i++) {
        if (data[i]!= 'a' + ((int)arg % 26)) {
            printf("Error in data\n");
            exit(1);
        }
    }
    return NULL;
}

int main() {
    int i;
    FILE *fp;
    sem_init(&sem, 0, 0);
    fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    for (i = 0; i < DATA_SIZE; i++) {
        fputc('a', fp);
    }
    fclose(fp);
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, writer, (void *)i);
        pthread_create(&threads[i], NULL, reader, (void *)i);
    }
    for (i = 0; i < NUM_THREADS * 2; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}