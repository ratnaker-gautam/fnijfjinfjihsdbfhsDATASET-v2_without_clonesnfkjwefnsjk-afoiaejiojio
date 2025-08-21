//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_SUBSCRIBERS 10
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char *subscribers[MAX_SUBSCRIBERS];
    int count;
    pthread_mutex_t mutex;
} MailingList;

MailingList mailingList;

// Function to initialize mailing list
void initializeMailingList() {
    mailingList.count = 0;
    pthread_mutex_init(&mailingList.mutex, NULL);
}

// Function to subscribe a user to the mailing list
void subscribe(const char *email) {
    pthread_mutex_lock(&mailingList.mutex);
    
    if (mailingList.count < MAX_SUBSCRIBERS) {
        mailingList.subscribers[mailingList.count] = strdup(email);
        mailingList.count++;
        printf("%s has subscribed successfully!\n", email);
    } else {
        printf("Mailing list is full! Cannot subscribe %s.\n", email);
    }
    
    pthread_mutex_unlock(&mailingList.mutex);
}

// Function to unsubscribe a user from the mailing list
void unsubscribe(const char *email) {
    pthread_mutex_lock(&mailingList.mutex);
    
    for (int i = 0; i < mailingList.count; i++) {
        if (strcmp(mailingList.subscribers[i], email) == 0) {
            free(mailingList.subscribers[i]);
            mailingList.subscribers[i] = mailingList.subscribers[mailingList.count - 1];
            mailingList.subscribers[mailingList.count - 1] = NULL;
            mailingList.count--;
            printf("%s has unsubscribed successfully!\n", email);
            break;
        }
    }
    
    pthread_mutex_unlock(&mailingList.mutex);
}

// Function to broadcast a message to all subscribers
void *broadcastMessage(void *message) {
    pthread_mutex_lock(&mailingList.mutex);
    char *msg = (char *)message;

    printf("Broadcasting message: %s\n", msg);
    for (int i = 0; i < mailingList.count; i++) {
        printf("Sent to: %s\n", mailingList.subscribers[i]);
    }

    pthread_mutex_unlock(&mailingList.mutex);
    return NULL;
}

int main() {
    initializeMailingList();
    
    subscribe("user1@example.com");
    subscribe("user2@example.com");
    subscribe("user3@example.com");
    
    char message[MAX_MESSAGE_LENGTH];
    
    // Simulated user input for message
    strcpy(message, "Hello, this is a test message!");
    
    pthread_t broadcastThread;
    if (pthread_create(&broadcastThread, NULL, broadcastMessage, (void *)message)) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    pthread_join(broadcastThread, NULL);
    
    unsubscribe("user2@example.com");
    unsubscribe("user3@example.com");
    
    // Clean up remaining subscribers
    for (int i = 0; i < mailingList.count; i++) {
        free(mailingList.subscribers[i]);
    }

    pthread_mutex_destroy(&mailingList.mutex);
    
    return 0;
}