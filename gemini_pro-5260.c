//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a single spam message
#define MAX_MESSAGE_LENGTH 1024

// Define the number of messages to test
#define NUM_MESSAGES 10

// Define the spam words list
const char *spam_words[] = {
    "free",
    "money",
    "win",
    "prize",
    "click",
    "here",
    "now",
    "today",
    "limited",
    "time"
};

// Define the number of spam words
#define NUM_SPAM_WORDS 10

// Checks if a message is spam based on the spam words list
int is_spam(const char *message) {
    // Initialize the spam score to 0
    int spam_score = 0;

    // Iterate over the spam words list
    for (int i = 0; i < NUM_SPAM_WORDS; i++) {
        // Check if the message contains the current spam word
        if (strstr(message, spam_words[i]) != NULL) {
            // Increase the spam score if the message contains the current spam word
            spam_score++;
        }
    }

    // Return 1 if the spam score is greater than or equal to 3, otherwise return 0
    return spam_score >= 3;
}

// Tests a list of messages for spam
void test_messages(const char *messages[], int num_messages) {
    // Iterate over the messages list
    for (int i = 0; i < num_messages; i++) {
        // Check if the current message is spam
        if (is_spam(messages[i])) {
            // Print the message if it is spam
            printf("Message %d is spam: %s\n", i + 1, messages[i]);
        }
    }
}

int main() {
    // Define the list of messages to test
    const char *messages[] = {
        "This is a normal message.",
        "This message contains the spam word 'free'.",
        "This message contains the spam words 'free' and 'win'.",
        "This message contains the spam words 'free', 'win', and 'click here'.",
        "This message contains the spam words 'free', 'win', 'click here', and 'now'.",
        "This message contains the spam words 'free', 'win', 'click here', 'now', and 'today'.",
        "This message contains the spam words 'free', 'win', 'click here', 'now', 'today', and 'limited time'.",
        "This message contains the spam words 'free', 'win', 'click here', 'now', 'today', 'limited time', and 'money'.",
        "This message contains the spam words 'free', 'win', 'click here', 'now', 'today', 'limited time', 'money', and 'prize'.",
        "This message contains all of the spam words."
    };

    // Test the messages for spam
    test_messages(messages, NUM_MESSAGES);

    return 0;
}