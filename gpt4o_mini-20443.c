//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MSG_LENGTH 256
#define SPAM_THRESHOLD 5

typedef struct {
    char messages[MAX_MESSAGES][MSG_LENGTH];
    int count;
    pthread_mutex_t lock;
} MessageQueue;

MessageQueue msgQueue;

void *detect_spam(void *arg) {
    char *user_id = (char *)arg;
    int spam_count = 0;

    while (1) {
        pthread_mutex_lock(&msgQueue.lock);
        if (msgQueue.count > 0) {
            char *message = msgQueue.messages[--msgQueue.count];
            pthread_mutex_unlock(&msgQueue.lock);

            // Check if the message is spam
            if (strstr(message, "cheap") || strstr(message, "buy now") || strstr(message, "click here")) {
                spam_count++;
            }

            if (spam_count >= SPAM_THRESHOLD) {
                printf("User [%s] is spamming! Detected %d spam messages.\n", user_id, spam_count);
                break;
            }
        } else {
            pthread_mutex_unlock(&msgQueue.lock);
            usleep(100000); // Sleep 100ms if no messages
        }
    }

    return NULL;
}

void *generate_messages(void *arg) {
    char *user_id = (char *)arg;

    for (int i = 0; i < 10; i++) {
        pthread_mutex_lock(&msgQueue.lock);
        if (msgQueue.count < MAX_MESSAGES) {
            snprintf(msgQueue.messages[msgQueue.count++], MSG_LENGTH, "Message %d from %s: cheap offers!", i + 1, user_id);
            printf("User [%s] sent a message: %s\n", user_id, msgQueue.messages[msgQueue.count - 1]);
        }
        pthread_mutex_unlock(&msgQueue.lock);
        usleep(500000); // Sleep 500ms between messages
    }

    return NULL;
}

int main() {
    pthread_t threads[2];
    pthread_mutex_init(&msgQueue.lock, NULL);
    msgQueue.count = 0;

    char *user1 = "User1";
    char *user2 = "User2";

    // Create threads for generating messages
    pthread_create(&threads[0], NULL, generate_messages, (void *)user1);
    pthread_create(&threads[1], NULL, detect_spam, (void *)user1);

    // Wait for threads to finish
    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);

    // Clean up and exit
    pthread_mutex_destroy(&msgQueue.lock);
    return 0;
}