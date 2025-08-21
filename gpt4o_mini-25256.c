//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count;
} MessageQueue;

void initializeQueue(MessageQueue* queue) {
    queue->count = 0;
}

void addMessage(MessageQueue* queue, const char* message) {
    if (queue->count < MAX_MESSAGES) {
        strncpy(queue->messages[queue->count], message, MAX_LENGTH);
        queue->messages[queue->count][MAX_LENGTH - 1] = '\0'; // Ensure null-termination
        queue->count++;
    } else {
        printf("Queue is full! Can't add a new message.\n");
    }
}

int isSpam(const char* message) {
    const char* spamKeywords[] = {
        "win", "free", "click", "winner", "money", "offer", "risk-free", 
        "buy now", "limited time", "urgent", "call now", "exclusive"
    };
    int numKeywords = sizeof(spamKeywords) / sizeof(spamKeywords[0]);

    for (int i = 0; i < numKeywords; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // Detected as spam
        }
    }
    return 0; // Not spam
}

void processMessages(MessageQueue* queue) {
    printf("Processing Messages:\n");
    for (int i = 0; i < queue->count; i++) {
        printf("Message %d: %s\n", i + 1, queue->messages[i]);
        if (isSpam(queue->messages[i])) {
            printf("-> Spam detected!\n");
        } else {
            printf("-> Not Spam.\n");
        }
    }
}

void displayMenu() {
    printf("\n--- Spam Detection System ---\n");
    printf("1. Add Message\n");
    printf("2. Process Messages\n");
    printf("3. Exit\n");
    printf("-----------------------------\n");
}

int main() {
    MessageQueue queue;
    initializeQueue(&queue);

    while (1) {
        displayMenu();
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);

        getchar(); // Consume the newline character after entering choice

        if (choice == 1) {
            if (queue.count < MAX_MESSAGES) {
                char message[MAX_LENGTH];
                printf("Enter the message: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = 0; // Remove the trailing newline
                addMessage(&queue, message);
            } else {
                printf("Queue is full! Unable to add more messages.\n");
            }
        } else if (choice == 2) {
            processMessages(&queue);
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }

    printf("Exiting Spam Detection System. Goodbye!\n");

    return 0;
}