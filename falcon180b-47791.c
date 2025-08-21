//Falcon-180B DATASET v1.0 Category: File handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_FILE_SIZE 1000000
#define MAX_THREADS 10

FILE *file;
char *filename = "example.txt";
int file_size = 0;
int num_threads = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

void *write_to_file(void *arg) {
    char *data = (char *) arg;
    int data_size = strlen(data);

    pthread_mutex_lock(&mutex);
    while (file_size >= MAX_FILE_SIZE) {
        pthread_cond_wait(&condition, &mutex);
    }
    file_size += data_size;
    pthread_mutex_unlock(&mutex);

    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    fprintf(fp, "%s", data);
    fclose(fp);

    pthread_exit(0);
}

int main() {
    srand(time(NULL));

    file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    for (int i = 0; i < MAX_FILE_SIZE; i++) {
        fprintf(file, "%c", rand() % 26 + 'a');
    }

    fclose(file);

    int rc;
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, write_to_file, (void *) "Thread ");
        if (rc) {
            printf("Error creating thread\n");
            exit(1);
        }
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have finished\n");

    return 0;
}