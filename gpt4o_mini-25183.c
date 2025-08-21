//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256
#define SPAM_THRESHOLD 5

typedef struct {
    char message[MESSAGE_LENGTH];
    int count;
} Message;

Message messages[MAX_MESSAGES];
int message_count = 0;

bool is_spam(char *msg) {
    // Convert to lowercase for consistent comparison
    for (int i = 0; msg[i]; i++) {
        msg[i] = tolower(msg[i]);
    }

    // Check if the message is present
    for (int i = 0; i < message_count; i++) {
        if (strcmp(messages[i].message, msg) == 0) {
            messages[i].count++;
            return messages[i].count >= SPAM_THRESHOLD;
        }
    }

    // If it's a new message, add to the array
    if (message_count < MAX_MESSAGES) {
        strncpy(messages[message_count].message, msg, MESSAGE_LENGTH - 1);
        messages[message_count].message[MESSAGE_LENGTH - 1] = '\0'; // Null terminate
        messages[message_count].count = 1;
        message_count++;
    }
    return false;
}

void print_spam_messages() {
    printf("Detected Spam Messages:\n");
    for (int i = 0; i < message_count; i++) {
        if (messages[i].count >= SPAM_THRESHOLD) {
            printf("Message: '%s' | Occurrences: %d\n", messages[i].message, messages[i].count);
        }
    }
}

int main() {
    char input[MESSAGE_LENGTH];
    
    printf("Welcome to the C Spam Detection System!\n");
    printf("Enter messages (type 'exit' to quit):\n");

    while (true) {
        printf("> ");
        fgets(input, MESSAGE_LENGTH, stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (is_spam(input)) {
            printf("Spam detected!\n");
        } else {
            printf("Message accepted.\n");
        }
    }

    print_spam_messages();
    return 0;
}