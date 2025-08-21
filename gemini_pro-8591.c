//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a spam message
#define MAX_SPAM_SIZE 1024

// Define the number of spam keywords
#define NUM_SPAM_KEYWORDS 10

// Define the spam keywords
char *spam_keywords[] = {
    "free",
    "money",
    "win",
    "prize",
    "offer",
    "click",
    "subscribe",
    "unsubscribe",
    "remove",
    "stop"
};

// Define the function to check if a message is spam
int is_spam(char *message) {
    // Iterate over the spam keywords
    for (int i = 0; i < NUM_SPAM_KEYWORDS; i++) {
        // Check if the message contains the spam keyword
        if (strstr(message, spam_keywords[i]) != NULL) {
            // The message contains the spam keyword, so it is spam
            return 1;
        }
    }

    // The message does not contain any spam keywords, so it is not spam
    return 0;
}

// Define the function to test the spam detection system
void test_spam_detection_system() {
    // Define the test messages
    char *test_messages[] = {
        "This is a legitimate message.",
        "This is a spam message. It contains the word \"free\".",
        "This is another spam message. It contains the word \"win\".",
        "This is a third spam message. It contains the word \"prize\"."
    };

    // Iterate over the test messages
    for (int i = 0; i < 4; i++) {
        // Check if the message is spam
        int is_spam_result = is_spam(test_messages[i]);

        // Print the test results
        printf("Test message %d: %s\n", i + 1, test_messages[i]);
        printf("Is spam: %s\n", is_spam_result ? "yes" : "no");
        printf("\n");
    }
}

// Define the main function
int main() {
    // Test the spam detection system
    test_spam_detection_system();

    return 0;
}