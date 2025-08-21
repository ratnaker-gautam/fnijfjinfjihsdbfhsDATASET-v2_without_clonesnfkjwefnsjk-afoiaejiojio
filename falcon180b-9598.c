//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 100

typedef struct {
    int id;
    char name[20];
} thread_data_t;

sem_t mutex;
sem_t full, empty;
char buffer[BUFFER_SIZE];
int front = 0, rear = -1;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, NUM_THREADS);
}

void push(char ch) {
    sem_wait(&empty);
    sem_wait(&mutex);

    if (rear == BUFFER_SIZE - 1)
        rear = 0;
    else
        rear++;

    buffer[rear] = ch;

    if (front == -1)
        front = 0;

    printf("Pushed character %c into the buffer\n", ch);

    sem_post(&mutex);
    sem_post(&full);
}

char pop() {
    char ch;
    sem_wait(&full);
    sem_wait(&mutex);

    if (front == rear) {
        printf("Buffer is empty\n");
        sem_post(&mutex);
        sem_post(&empty);
        return -1;
    }

    ch = buffer[front];
    if (front == BUFFER_SIZE - 1)
        front = 0;
    else
        front++;

    printf("Popped character %c from the buffer\n", ch);

    sem_post(&mutex);
    sem_post(&empty);

    return ch;
}

void* thread_func(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;
    int i;

    for (i = 0; i < 10; i++) {
        push(data->name[i]);
        usleep(100000); // sleep for 100ms
    }

    return NULL;
}

int main() {
    thread_data_t thread_data[NUM_THREADS];
    pthread_t threads[NUM_THREADS];

    init_semaphores();

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        strcpy(thread_data[i].name, "Thread ");
        thread_data[i].name[9] += i + 1;

        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}