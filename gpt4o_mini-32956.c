//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGE_LENGTH 256
#define SPAM_KEYWORDS 10
#define MAX_SPAM_WORD_LENGTH 20

// List of known spam keywords
const char *spam_keywords[SPAM_KEYWORDS] = {
    "free", "winner", "click", "buy", "urgent",
    "money", "offer", "win", "prize", "act now"
};

bool is_spam(const char *message) {
    // Convert message to lowercase for uniform comparison
    char lower_message[MAX_MESSAGE_LENGTH];
    int i = 0;
    while (message[i] && i < MAX_MESSAGE_LENGTH - 1) {
        lower_message[i] = tolower(message[i]);
        i++;
    }
    lower_message[i] = '\0';

    // Check for presence of spam keywords
    for (int j = 0; j < SPAM_KEYWORDS; j++) {
        if (strstr(lower_message, spam_keywords[j]) != NULL) {
            return true; // Spam detected!
        }
    }

    return false; // No spam detected
}

void display_message_result(const char *message) {
    printf("\nAnalyzing message: \"%s\"\n", message);
    if (is_spam(message)) {
        printf("🚫 Spam detected! Be cautious.\n");
    } else {
        printf("✅ This message seems clean!\n");
    }
}

int main() {
    printf("🎉 Welcome to the C Spam Detection System! 🎉\n");
    printf("📩 Enter your messages below, or type 'exit' to quit.\n");

    char message[MAX_MESSAGE_LENGTH];

    while (true) {
        printf("\nEnter your message: ");
        fgets(message, sizeof(message), stdin);
        
        // Remove newline character from string input
        message[strcspn(message, "\n")] = 0;

        if (strcmp(message, "exit") == 0) {
            printf("👋 Thank you for using the C Spam Detection System! Goodbye!\n");
            break; // Exit the loop
        }

        display_message_result(message);
    }

    return 0;
}