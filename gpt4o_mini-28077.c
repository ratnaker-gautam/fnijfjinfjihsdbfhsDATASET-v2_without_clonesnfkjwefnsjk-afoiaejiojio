//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_MESSAGES 100
#define THRESHOLD 5
#define USERNAME_LEN 20
#define MESSAGE_LEN 100

typedef struct {
    char username[USERNAME_LEN];
    char message[MESSAGE_LEN];
} Message;

typedef struct {
    Message messages[MAX_MESSAGES];
    int count;
} MessageQueue;

MessageQueue queue;
pthread_mutex_t queue_lock;
pthread_cond_t queue_cond;

void *producer(void *arg) {
    char input[USERNAME_LEN + MESSAGE_LEN];
    while (1) {
        printf("Enter username and message (format: username:message): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        char *colon_ptr = strchr(input, ':');
        if (colon_ptr == NULL) {
            printf("Invalid format, please use username:message\n");
            continue;
        }

        *colon_ptr = '\0'; // Split the input into username and message
        char *username = input;
        char *message = colon_ptr + 1;
        message[strcspn(message, "\n")] = '\0'; // Remove newline character

        pthread_mutex_lock(&queue_lock);
        if (queue.count < MAX_MESSAGES) {
            snprintf(queue.messages[queue.count].username, USERNAME_LEN, "%s", username);
            snprintf(queue.messages[queue.count].message, MESSAGE_LEN, "%s", message);
            queue.count++;
            pthread_cond_signal(&queue_cond);
        } else {
            printf("Message queue full! Message not added.\n");
        }
        pthread_mutex_unlock(&queue_lock);
    }
    return NULL;
}

void *consumer(void *arg) {
    while (1) {
        pthread_mutex_lock(&queue_lock);
        while (queue.count == 0) {
            pthread_cond_wait(&queue_cond, &queue_lock);
        }

        // Simple spam detection logic
        char *last_username = queue.messages[queue.count - 1].username;
        int spam_count = 1;

        for (int i = queue.count - 2; i >= 0; i--) {
            if (strcmp(queue.messages[i].username, last_username) == 0) {
                spam_count++;
            } else {
                break;
            }
        }

        Message current_message = queue.messages[--queue.count]; // Dequeue the message
        pthread_mutex_unlock(&queue_lock);

        if (spam_count >= THRESHOLD) {
            printf("SPAM detected from user '%s': %s\n", current_message.username, current_message.message);
        } else {
            printf("User '%s': %s\n", current_message.username, current_message.message);
        }
    }
    return NULL;
}

int main() {
    pthread_t prod_thread, cons_thread;

    pthread_mutex_init(&queue_lock, NULL);
    pthread_cond_init(&queue_cond, NULL);
    queue.count = 0;

    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    pthread_mutex_destroy(&queue_lock);
    pthread_cond_destroy(&queue_cond);
    
    return 0;
}