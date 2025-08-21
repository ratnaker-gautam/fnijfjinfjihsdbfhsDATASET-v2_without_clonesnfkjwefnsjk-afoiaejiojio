//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_THREADS 5
#define BUFFER_SIZE 256
#define MESSAGES 10

typedef struct {
    int id;
    char message[BUFFER_SIZE];
} ThreadData;

pthread_mutex_t lock;
ThreadData messages[MESSAGES];
int message_count = 0;

void *producer(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    
    for (int i = 0; i < MESSAGES; i++) {
        pthread_mutex_lock(&lock);
        
        snprintf(data->message, BUFFER_SIZE, "Msg %d from Thread %d", i, data->id);
        messages[message_count++] = *data; // Store the message
        printf("Produced: %s\n", data->message);
        
        pthread_mutex_unlock(&lock);
        sleep(rand() % 3); // Simulate variable production time
    }

    return NULL;
}

void *consumer(void *arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        
        if (message_count > 0) {
            ThreadData data = messages[--message_count];
            printf("Consumed: %s\n", data.message);
            pthread_mutex_unlock(&lock);
            sleep(rand() % 2); // Simulate variable consumption time
        } else {
            pthread_mutex_unlock(&lock);
            break; // No more messages, exit
        }
    }

    return NULL;
}

int main() {
    pthread_t producers[MAX_THREADS], consumers[MAX_THREADS];
    ThreadData producer_data[MAX_THREADS];

    pthread_mutex_init(&lock, NULL);
    srand(time(NULL));

    // Create producer threads
    for (int i = 0; i < MAX_THREADS; i++) {
        producer_data[i].id = i + 1;
        pthread_create(&producers[i], NULL, producer, (void *)&producer_data[i]);
    }

    // Create consumer threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&consumers[i], NULL, consumer, NULL);
    }

    // Wait for both producers and consumers to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(producers[i], NULL);
    }
    
    // Consume remaining messages
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(consumers[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}