//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define NUM_THREADS 4

typedef struct {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int start;
    int end;
} MessageBatch;

const char* spam_keywords[] = {"free", "winner", "click", "buy", "prize", "spam", "discount", "offer"};
const int num_keywords = sizeof(spam_keywords) / sizeof(spam_keywords[0]);

pthread_mutex_t lock;
int spam_count = 0;

bool is_spam(const char* message) {
    for (int i = 0; i < num_keywords; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

void* check_messages(void* arg) {
    MessageBatch* batch = (MessageBatch*)arg;
    int local_spam_count = 0;

    for (int i = batch->start; i < batch->end; i++) {
        if (is_spam(batch->messages[i])) {
            local_spam_count++;
            printf("Spam Detected: %s\n", batch->messages[i]);
        }
    }

    pthread_mutex_lock(&lock);
    spam_count += local_spam_count;
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    MessageBatch batches[NUM_THREADS];
    int total_messages;
    
    // Example messages input
    char input[MAX_MESSAGES * MAX_LENGTH];
    printf("Enter the total number of messages (up to %d): ", MAX_MESSAGES);
    scanf("%d", &total_messages);
    getchar(); // clears the newline

    if (total_messages > MAX_MESSAGES) {
        printf("Exceeded maximum number of messages. Please run again.\n");
        return 1;
    }

    printf("Enter messages:\n");
    for (int i = 0; i < total_messages; i++) {
        fgets(batches[0].messages[i], MAX_LENGTH, stdin);
        batches[0].messages[i][strcspn(batches[0].messages[i], "\n")] = 0; // Remove newline
    }

    pthread_mutex_init(&lock, NULL);
    
    int batch_size = total_messages / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        batches[i].start = i * batch_size;
        batches[i].end = (i == NUM_THREADS - 1) ? total_messages : (i + 1) * batch_size;
        pthread_create(&threads[i], NULL, check_messages, &batches[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total spam messages detected: %d\n", spam_count);
    
    pthread_mutex_destroy(&lock);
    return 0;
}