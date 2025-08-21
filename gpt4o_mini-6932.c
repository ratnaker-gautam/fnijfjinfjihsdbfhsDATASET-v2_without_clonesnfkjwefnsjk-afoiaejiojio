//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256

typedef struct {
    char messages[MAX_MESSAGES][MESSAGE_LENGTH];
    int count;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} MessageQueue;

MessageQueue queue;

void* producer(void* arg) {
    char* predefinedMessages[] = {
        "Buy now and save big!", 
        "Limited time offer!", 
        "You have won a prize!",
        "Act fast, this won't last!",
        "Congratulations! You are a winner!",
        "Get rich quick!",
        "Earn money from home!",
        "Meeting urgent requirements!",
        "Exclusive deal just for you!",
        "Call this number now!"
    };
    
    for(int i = 0; i < 50; i++) {
        pthread_mutex_lock(&queue.lock);
        
        if (queue.count < MAX_MESSAGES) {
            strcpy(queue.messages[queue.count++], predefinedMessages[rand() % 10]);
            printf("Produced: %s\n", queue.messages[queue.count - 1]);
            pthread_cond_signal(&queue.cond);
        }
        
        pthread_mutex_unlock(&queue.lock);
        usleep(100000); // Simulate time taken to produce messages
    }
    
    return NULL;
}

void* consumer(void* arg) {
    while (1) {
        pthread_mutex_lock(&queue.lock);
        
        while (queue.count == 0) {
            pthread_cond_wait(&queue.cond, &queue.lock);
        }
        
        char* message = queue.messages[--queue.count];
        printf("Consumed: %s\n", message);

        // Spam detection logic
        if (strstr(message, "win") || strstr(message, "offer") || strstr(message, "buy")) {
            printf("SPAM DETECTED: %s\n", message);
        }
        
        pthread_mutex_unlock(&queue.lock);
        usleep(150000); // Simulate processing time
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));
    queue.count = 0;
    pthread_mutex_init(&queue.lock, NULL);
    pthread_cond_init(&queue.cond, NULL);

    pthread_t producerThread, consumerThread;

    pthread_create(&producerThread, NULL, producer, NULL);
    pthread_create(&consumerThread, NULL, consumer, NULL);

    pthread_join(producerThread, NULL);
    
    // As an example case, terminate the consumer after production
    pthread_cancel(consumerThread);
    pthread_join(consumerThread, NULL);

    pthread_mutex_destroy(&queue.lock);
    pthread_cond_destroy(&queue.cond);
    
    return 0;
}