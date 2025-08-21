//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// List of spam keywords
const char *spam_keywords[] = {
    "free", "win", "winner", "urgent", "buy now", "click here", "limited time", "act now", "make money", "subscribe"
};

bool is_spam(const char *message) {
    // Check if the message contains any of the spam keywords
    for (int i = 0; i < sizeof(spam_keywords) / sizeof(spam_keywords[0]); i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return true; // Message is spam
        }
    }
    return false; // Message is not spam
}

void get_messages(char messages[][MAX_LENGTH], int *count) {
    printf("Enter messages (type 'end' to stop):\n");
    
    while (*count < MAX_MESSAGES) {
        printf("Message %d: ", *count + 1);
        fgets(messages[*count], MAX_LENGTH, stdin);
        // Remove trailing newline if it exists
        messages[*count][strcspn(messages[*count], "\n")] = '\0'; 
        
        if (strcmp(messages[*count], "end") == 0) {
            break; // Stop reading messages
        }

        (*count)++;
    }
}

void analyze_messages(char messages[][MAX_LENGTH], int count) {
    printf("\nAnalyzing messages...\n");
    
    for (int i = 0; i < count; i++) {
        if (is_spam(messages[i])) {
            printf("Message %d is considered SPAM: \"%s\"\n", i + 1, messages[i]);
        } else {
            printf("Message %d is clean: \"%s\"\n", i + 1, messages[i]);
        }
    }
}

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int message_count = 0;

    get_messages(messages, &message_count);
    analyze_messages(messages, message_count);

    printf("\nEnd of spam detection system.\n");
    return 0;
}