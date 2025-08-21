//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 512

// Function to sanitize and simplify messages for comparison
void sanitize_message(char *message, char *sanitized) {
    int index = 0;
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i]) || isspace(message[i])) {
            sanitized[index++] = tolower(message[i]);
        }
    }
    sanitized[index] = '\0'; // Null-terminate the sanitized string
}

// Function to check if the message is spam based on specific keywords
bool is_spam(const char *message) {
    const char *spam_keywords[] = {
        "win", "free", "winner", "click", "urgent", "limited time", "offer", "buy now",
        "exclusive", "buy", "apply now", "clearance", "special promotion", "cash bonus", 
        "act now", "credit", "discount", "lowest price", "deal"
    };
    int spam_keywords_count = sizeof(spam_keywords) / sizeof(spam_keywords[0]);

    // Check for spam keywords
    for (int i = 0; i < spam_keywords_count; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Function to analyze messages
void analyze_messages(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    int spam_count = 0;
    char sanitized[MAX_LENGTH];

    printf("Analyzing %d messages...\n", count);

    for (int i = 0; i < count; i++) {
        // Sanitize message before checking
        sanitize_message(messages[i], sanitized);
        
        // Check if sanitized message is spam
        if (is_spam(sanitized)) {
            printf("Message %d: [SPAM] %s\n", i + 1, messages[i]);
            spam_count++;
        } else {
            printf("Message %d: [NOT SPAM] %s\n", i + 1, messages[i]);
        }
    }

    printf("Total Spam Messages: %d out of %d\n", spam_count, count);
}

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count = 0;

    printf("Welcome to the Spam Detection System!\n");
    printf("Please enter messages (type 'exit' to finish):\n");

    while (count < MAX_MESSAGES) {
        printf("Message %d: ", count + 1);
        fgets(messages[count], MAX_LENGTH, stdin);

        // Remove newline character if present
        messages[count][strcspn(messages[count], "\n")] = 0;

        // Exit condition
        if (strcmp(messages[count], "exit") == 0) {
            break;
        }

        count++;
    }

    // Analyze the collected messages
    analyze_messages(messages, count);

    return 0;
}