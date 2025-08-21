//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORDS 5

// Function prototypes
bool is_spam(const char *message);
void print_results(const char messages[][MAX_LENGTH], const bool results[], int count);
void to_lowercase(char *str);

const char *spam_keywords[SPAM_KEYWORDS] = {
    "win a free",
    "click here",
    "buy now",
    "act now",
    "limited time offer"
};

// Check if the message contains any spam keywords
bool is_spam(const char *message) {
    char temporal_msg[MAX_LENGTH];
    strcpy(temporal_msg, message);
    to_lowercase(temporal_msg);
    
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(temporal_msg, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Helper function to convert string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Print results for spam detection
void print_results(const char messages[][MAX_LENGTH], const bool results[], int count) {
    printf("Spam Detection Results:\n");
    for (int i = 0; i < count; i++) {
        if (results[i]) {
            printf("[SPAM] %s\n", messages[i]);
        } else {
            printf("[NOT SPAM] %s\n", messages[i]);
        }
    }
}

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH] = {
        "Congratulations! You won a free iPhone!",
        "Click here for a special discount.",
        "Meeting at 10 AM tomorrow.",
        "Buy now and get a 50% discount!",
        "Your invoice is attached.",
        "Act now, limited time offer!",
        "Join our newsletter to get the latest news.",
        "You have a new message from John.",
        "This is not spam, I promise.",
        "Get rich quick with this one weird trick!"
    };

    bool results[MAX_MESSAGES];
    int msg_count = 10; // Total number of messages

    // Process each message to check for spam
    for (int i = 0; i < msg_count; i++) {
        results[i] = is_spam(messages[i]);
    }

    // Print results
    print_results(messages, results, msg_count);

    return 0;
}