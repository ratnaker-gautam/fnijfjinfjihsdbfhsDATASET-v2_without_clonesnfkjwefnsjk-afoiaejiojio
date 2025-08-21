//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_SUBSCRIBERS 100
#define MAX_MESSAGE_SIZE 512
#define MAX_THREADS 10

typedef struct {
    char name[32];
    char email[64];
} Subscriber;

typedef struct {
    char subject[64];
    char message[MAX_MESSAGE_SIZE];
    Subscriber* recipient;
} Message;

typedef struct {
    pthread_t thread_id;
    int index;
} ThreadData;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

Message messages[MAX_MESSAGE_SIZE];
int num_messages = 0;

void* send_message_thread(void* data) {
    ThreadData* thread_data = (ThreadData*)data;
    Message* message = &messages[thread_data->index];

    printf("Sending message to %s (%s)\n", message->recipient->name, message->recipient->email);

    // Code to send email goes here

    pthread_exit(NULL);
}

int main() {
    // Initialize subscriber list
    strcpy(subscribers[0].name, "John Doe");
    strcpy(subscribers[0].email, "john@example.com");
    num_subscribers = 1;

    // Initialize message list
    strcpy(messages[0].subject, "Test Message");
    strcpy(messages[0].message, "This is a test message.");
    messages[0].recipient = &subscribers[0];
    num_messages = 1;

    // Create threads to send messages
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    for (int i = 0; i < num_messages; i++) {
        thread_data[i].index = i;
        pthread_create(&threads[i], NULL, send_message_thread, &thread_data[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < num_messages; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}