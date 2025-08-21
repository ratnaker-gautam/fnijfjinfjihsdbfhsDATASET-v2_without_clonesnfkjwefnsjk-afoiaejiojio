//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 5
#define MAX_LINES 1000

int lines_read = 0;
int lines_written = 0;

sem_t read_sem;
sem_t write_sem;

void init_semaphores() {
    sem_init(&read_sem, 0, 1);
    sem_init(&write_sem, 0, 1);
}

void *reader(void *arg) {
    char line[MAX_LINES];
    int count = 0;

    while (count < 10) {
        sem_wait(&read_sem);
        fgets(line, MAX_LINES, stdin);
        printf("Thread %d read line: %s\n", (int)arg, line);
        lines_read++;
        sem_post(&write_sem);
        count++;
    }

    return NULL;
}

void *writer(void *arg) {
    char line[MAX_LINES];

    for (int i = 0; i < 20; i++) {
        sprintf(line, "Thread %d wrote line %d\n", (int)arg, i);
        printf("Thread %d writing line: %s", (int)arg, line);
        fputs(line, stdout);
        lines_written++;
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    int num_threads = 0;

    init_semaphores();

    for (int i = 0; i < MAX_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, reader, (void *)i) == 0) {
            thread_ids[num_threads++] = i;
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[thread_ids[i]], NULL);
    }

    return 0;
}