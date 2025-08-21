//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <semaphore.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_MSG_SIZE 100

sem_t mutex;
sem_t full;
sem_t empty;

char msg_buffer[MAX_MSG_SIZE];
int read_pos = 0;
int write_pos = 0;
int buffer_size = 0;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, NUM_THREADS);
}

void enqueue(char* msg) {
    sem_wait(&mutex);
    strcpy(&msg_buffer[write_pos], msg);
    write_pos = (write_pos + strlen(msg)) % MAX_MSG_SIZE;
    buffer_size++;
    sem_post(&mutex);
    sem_post(&full);
}

char* dequeue() {
    char* msg = NULL;
    sem_wait(&mutex);
    if (buffer_size > 0) {
        msg = strndup(&msg_buffer[read_pos], strlen(&msg_buffer[read_pos]));
        read_pos = (read_pos + strlen(&msg_buffer[read_pos])) % MAX_MSG_SIZE;
        buffer_size--;
    }
    sem_post(&mutex);
    return msg;
}

void* thread_func(void* arg) {
    int id = *((int*) arg);
    char* msg = NULL;

    while (1) {
        sem_wait(&empty);
        msg = dequeue();
        if (msg == NULL) {
            sem_post(&full);
            continue;
        }

        printf("Thread %d received message: %s\n", id, msg);
        free(msg);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    init_semaphores();

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    char msg1[] = "Hello from thread 1";
    enqueue(msg1);

    char msg2[] = "Hello from thread 2";
    enqueue(msg2);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}