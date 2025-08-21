//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 1000
#define MAX_LENGTH 256
#define THRESHOLD 5

// Structure to represent a message
typedef struct {
    char content[MAX_LENGTH];
    int frequency;
} Message;

// Function to initialize the messages
void initMessages(Message messages[]) {
    for (int i = 0; i < MAX_MESSAGES; i++) {
        strcpy(messages[i].content, "");
        messages[i].frequency = 0;
    }
}

// Function to check if the message is repetitive
bool isRepetitive(char *newMessage, Message messages[], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(messages[i].content, newMessage) == 0) {
            messages[i].frequency++;
            return true;
        }
    }
    return false;
}

// Function to record a new message
void recordMessage(char *newMessage, Message messages[], int *count) {
    if (isRepetitive(newMessage, messages, *count)) {
        return;
    }
    strcpy(messages[*count].content, newMessage);
    messages[*count].frequency = 1;
    (*count)++;
}

// Function to print spam messages
void printSpamMessages(Message messages[], int count) {
    printf("Spam Messages Detected:\n");
    for (int i = 0; i < count; i++) {
        if (messages[i].frequency >= THRESHOLD) {
            printf("Message: \"%s\" | Frequency: %d\n", messages[i].content, messages[i].frequency);
        }
    }
}

int main() {
    Message messages[MAX_MESSAGES];
    initMessages(messages);

    int count = 0;
    char userInput[MAX_LENGTH];

    printf("Spam Detection System\n");
    printf("Type messages to analyze (type 'exit' to finish):\n");

    while (1) {
        printf("Enter message: ");
        fgets(userInput, MAX_LENGTH, stdin);
        userInput[strcspn(userInput, "\n")] = 0; // Remove trailing newline

        if (strcmp(userInput, "exit") == 0) {
            break;
        }

        recordMessage(userInput, messages, &count);
    }

    printSpamMessages(messages, count);
    
    return 0;
}