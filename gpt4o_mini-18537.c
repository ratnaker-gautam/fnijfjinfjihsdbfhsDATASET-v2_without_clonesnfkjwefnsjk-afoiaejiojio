//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256
#define SPAM_KEYWORDS_COUNT 3
#define SPAM_THRESHOLD 2

char *spam_keywords[SPAM_KEYWORDS_COUNT] = {
    "buy now",
    "limited offer",
    "click here"
};

char *messages[MAX_MESSAGES];
int message_count = 0;
pthread_mutex_t mutex;

void *detect_spam(void *arg) {
    for (int i = 0; i < message_count; i++) {
        // Lock mutex to ensure thread-safety
        pthread_mutex_lock(&mutex);
        char *message = messages[i];
        pthread_mutex_unlock(&mutex);

        int spam_score = 0;
        for (int j = 0; j < SPAM_KEYWORDS_COUNT; j++) {
            if (strstr(message, spam_keywords[j]) != NULL) {
                spam_score++;
            }
        }

        if (spam_score >= SPAM_THRESHOLD) {
            printf("Message %d identified as SPAM: \"%s\"\n", i + 1, message);
        } else {
            printf("Message %d is CLEAN: \"%s\"\n", i + 1, message);
        }
    }
    return NULL;
}

void *input_messages(void *arg) {
    char buffer[MESSAGE_LENGTH];
    printf("Enter messages (type 'end' to finish):\n");
  
    while (1) {
        printf("> ");
        fgets(buffer, MESSAGE_LENGTH, stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove the newline character

        if (strcmp(buffer, "end") == 0) {
            break;
        }

        pthread_mutex_lock(&mutex);
        if (message_count < MAX_MESSAGES) {
            messages[message_count] = strdup(buffer);
            message_count++;
        } else {
            printf("Message limit reached!\n");
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t input_thread, detect_thread;

    pthread_mutex_init(&mutex, NULL);

    // Create the thread for inputting messages
    pthread_create(&input_thread, NULL, input_messages, NULL);
    
    // Create the thread for detecting spam
    pthread_create(&detect_thread, NULL, detect_spam, NULL);

    // Wait for both threads to finish
    pthread_join(input_thread, NULL);
    pthread_join(detect_thread, NULL);

    // Cleanup
    pthread_mutex_destroy(&mutex);
    
    // Free allocated memory
    for (int i = 0; i < message_count; i++) {
        free(messages[i]);
    }

    return 0;
}