//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_MESSAGES 10
#define MESSAGE_LENGTH 50

typedef struct {
    char message[MESSAGE_LENGTH];
    int message_id;
} HolographicMessage;

typedef struct {
    HolographicMessage messages[MAX_MESSAGES];
    int count;
    pthread_mutex_t lock;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} MessageQueue;

MessageQueue messageQueue;

void initializeQueue(MessageQueue* queue) {
    queue->count = 0;
    pthread_mutex_init(&queue->lock, NULL);
    pthread_cond_init(&queue->not_empty, NULL);
    pthread_cond_init(&queue->not_full, NULL);
}

void destroyQueue(MessageQueue* queue) {
    pthread_mutex_destroy(&queue->lock);
    pthread_cond_destroy(&queue->not_empty);
    pthread_cond_destroy(&queue->not_full);
}

void enqueue(MessageQueue* queue, HolographicMessage* msg) {
    pthread_mutex_lock(&queue->lock);
    while (queue->count == MAX_MESSAGES) {
        pthread_cond_wait(&queue->not_full, &queue->lock);
    }
    queue->messages[queue->count++] = *msg;
    pthread_cond_signal(&queue->not_empty);
    pthread_mutex_unlock(&queue->lock);
}

HolographicMessage dequeue(MessageQueue* queue) {
    HolographicMessage msg;
    pthread_mutex_lock(&queue->lock);
    while (queue->count == 0) {
        pthread_cond_wait(&queue->not_empty, &queue->lock);
    }
    msg = queue->messages[--queue->count];
    pthread_cond_signal(&queue->not_full);
    pthread_mutex_unlock(&queue->lock);
    
    return msg;
}

void* messageProducer(void* arg) {
    for (int i = 0; i < 20; i++) {
        HolographicMessage msg;
        snprintf(msg.message, sizeof(msg.message), "HoloMessage %d from the Fleet", i);
        msg.message_id = i;
        enqueue(&messageQueue, &msg);
        printf("Produced: %s\n", msg.message);
        usleep(rand() % 500000); // Sleep for a random time
    }
    return NULL;
}

void* messageConsumer(void* arg) {
    for (int i = 0; i < 20; i++) {
        HolographicMessage msg = dequeue(&messageQueue);
        printf("Consumed: %s\n", msg.message);
        usleep(rand() % 500000); // Sleep for a random time
    }
    return NULL;
}

int main() {
    pthread_t producer_thread;
    pthread_t consumer_thread;

    initializeQueue(&messageQueue);

    // Create producer thread
    pthread_create(&producer_thread, NULL, messageProducer, NULL);
    // Create consumer thread
    pthread_create(&consumer_thread, NULL, messageConsumer, NULL);

    // Join threads to the main thread
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    destroyQueue(&messageQueue);
    
    printf("Holographic communication processed successfully. Station shutting down...\n");
    return 0;
}