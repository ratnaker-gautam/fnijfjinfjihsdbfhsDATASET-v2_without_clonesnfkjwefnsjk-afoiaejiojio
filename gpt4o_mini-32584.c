//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MESSAGE_SIZE 256
#define SUSPICIOUS_WORD_COUNT 5
#define SUSPICIOUS_WORDS {"free", "click", "win", "urgent", "click here"}

typedef struct {
    char messages[MAX_MESSAGES][MESSAGE_SIZE];
    int count;
} MessageStore;

// Function to initialize the message store
void initMessageStore(MessageStore *store) {
    store->count = 0;
}

// Function to check if a message contains suspicious words
bool containsSuspiciousWords(const char *message) {
    const char *suspiciousWords[SUSPICIOUS_WORD_COUNT] = SUSPICIOUS_WORDS;
    for (int i = 0; i < SUSPICIOUS_WORD_COUNT; i++) {
        if (strstr(message, suspiciousWords[i]) != NULL) {
            return true; // Found a suspicious word
        }
    }
    return false; // No suspicious words found
}

// Function to normalize message by converting to lower case
void normalizeMessage(char *message) {
    for (int i = 0; message[i]; i++) {
        message[i] = tolower(message[i]);
    }
}

// Function to log messages for further analysis
void logMessage(const char *message) {
    FILE *logFile = fopen("spam_log.txt", "a");
    if (logFile != NULL) {
        fprintf(logFile, "%s\n", message);
        fclose(logFile);
    } else {
        fprintf(stderr, "Error opening log file\n");
    }
}

// Function to check and store messages
void checkMessages(MessageStore *store) {
    for (int i = 0; i < store->count; i++) {
        char normalizedMessage[MESSAGE_SIZE];
        strcpy(normalizedMessage, store->messages[i]);
        normalizeMessage(normalizedMessage);
        
        if (containsSuspiciousWords(normalizedMessage)) {
            printf("Spam detected: %s\n", store->messages[i]);
            logMessage(store->messages[i]);
        }
    }
}

// Function to input messages from the user
void inputMessages(MessageStore *store) {
    char input[MESSAGE_SIZE];
    printf("Enter messages (type 'exit' to finish):\n");
    while (store->count < MAX_MESSAGES) {
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        strcpy(store->messages[store->count], input);
        store->count++;
        
        printf("Message added: %s\n", input);
    }
}

int main() {
    MessageStore store;
    initMessageStore(&store);
    
    inputMessages(&store);
    
    checkMessages(&store);
    
    printf("Spam detection complete. Check spam_log.txt for details.\n");
    return 0;
}