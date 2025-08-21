//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 32

typedef struct {
    char keywords[MAX_KEYWORDS][MAX_KEYWORD_LENGTH];
    int keyword_count;
} SpamFilter;

void initialize_filter(SpamFilter *filter) {
    filter->keyword_count = 0;

    // Add spam keywords to the filter
    const char* default_keywords[] = {
        "free",
        "winner",
        "congratulations",
        "money",
        "prize",
        "click",
        "urgent",
        "offer",
        "limited",
        "win"
    };

    for (int i = 0; i < MAX_KEYWORDS && i < sizeof(default_keywords) / sizeof(default_keywords[0]); i++) {
        strncpy(filter->keywords[i], default_keywords[i], MAX_KEYWORD_LENGTH);
        filter->keywords[i][MAX_KEYWORD_LENGTH - 1] = '\0'; // Null terminate
        filter->keyword_count++;
    }
}

int is_spam_message(const SpamFilter *filter, const char *message) {
    for (int i = 0; i < filter->keyword_count; i++) {
        if (strstr(message, filter->keywords[i]) != NULL) {
            return 1; // Found a spam keyword
        }
    }
    return 0; // No spam keywords found
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void check_messages(const SpamFilter *filter) {
    char message[MAX_MESSAGE_LENGTH];

    printf("Enter messages to check for spam (enter 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(message, sizeof(message), stdin);
        
        // Remove newline character from the end
        size_t len = strlen(message);
        if (len > 0 && message[len - 1] == '\n') {
            message[len - 1] = '\0';
        }
        
        if (strcmp(message, "exit") == 0) {
            break; // Exit command
        }

        // Lowercase the message for comparison
        char messageLower[MAX_MESSAGE_LENGTH];
        strncpy(messageLower, message, MAX_MESSAGE_LENGTH);
        to_lowercase(messageLower);

        if (is_spam_message(filter, messageLower)) {
            printf("Detected spam message: \"%s\"\n", message);
        } else {
            printf("This message is not spam: \"%s\"\n", message);
        }
    }
}

int main() {
    SpamFilter filter;

    initialize_filter(&filter);
    check_messages(&filter);

    return 0;
}