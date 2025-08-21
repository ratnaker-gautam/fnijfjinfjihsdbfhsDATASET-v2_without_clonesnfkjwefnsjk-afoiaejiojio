//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char content[MAX_LENGTH];
} Message;

typedef struct {
    Message messages[MAX_MESSAGES];
    int count;
} MessageQueue;

void initializeQueue(MessageQueue *queue) {
    queue->count = 0;
}

int isSpam(const char *message) {
    const char *spamKeywords[] = {
        "free", "winner", "click here", "buy now", "limited time offer",
        "act now", "you have won", "urgent", "risk-free", "money-back"
    };
    int numKeywords = sizeof(spamKeywords) / sizeof(spamKeywords[0]);
    
    for (int i = 0; i < numKeywords; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // Message is considered spam
        }
    }
    
    return 0; // Message is not spam
}

void addMessage(MessageQueue *queue, const char *content) {
    if (queue->count < MAX_MESSAGES) {
        strncpy(queue->messages[queue->count].content, content, MAX_LENGTH - 1);
        queue->messages[queue->count].content[MAX_LENGTH - 1] = '\0'; // Ensure null termination
        queue->count++;
    } else {
        printf("Message queue is full!\n");
    }
}

void processMessages(MessageQueue *queue) {
    for (int i = 0; i < queue->count; i++) {
        if (isSpam(queue->messages[i].content)) {
            printf("Spam detected: '%s'\n", queue->messages[i].content);
        } else {
            printf("Legitimate message: '%s'\n", queue->messages[i].content);
        }
    }
}

void clearQueue(MessageQueue *queue) {
    queue->count = 0;
}

int main() {
    MessageQueue queue;
    initializeQueue(&queue);

    addMessage(&queue, "Congratulations! You have won a free vacation!");
    addMessage(&queue, "This is an important update regarding your account.");
    addMessage(&queue, "Act now to claim your risk-free trial!");
    addMessage(&queue, "The meeting has been moved to Friday.");
    addMessage(&queue, "Limited time offer! Buy now!");

    printf("Processing messages...\n");
    processMessages(&queue);

    // Clear the queue after processing
    clearQueue(&queue);
    printf("Queue cleared.\n");

    // Adding more messages for further processing
    addMessage(&queue, "You can earn money by working from home.");
    addMessage(&queue, "Reminder: Your appointment is scheduled for next week.");

    printf("\nProcessing new messages...\n");
    processMessages(&queue);

    return 0;
}