//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 256
#define SPAM_WORD_COUNT 5

const char* spam_words[SPAM_WORD_COUNT] = {
    "free",
    "win",
    "money",
    "click here",
    "urgent"
};

void to_lower_case(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_spam(char* message) {
    to_lower_case(message);
    for (int i = 0; i < SPAM_WORD_COUNT; i++) {
        if (strstr(message, spam_words[i]) != NULL) {
            printf("Alert! SPAM detected: '%s' contains '%s'\n", message, spam_words[i]);
            return 1;
        }
    }
    printf("Message seems legit: '%s' - no spam detected!\n", message);
    return 0;
}

void simulate_inbox() {
    char message[MAX_MESSAGE_LENGTH];

    printf("Welcome to the Spam Detection System!\n");
    printf("We will analyze your messages for spam... because who likes spam?\n\n");

    while (1) {
        printf("Enter your message (or type 'exit' to quit): ");
        fgets(message, MAX_MESSAGE_LENGTH, stdin);

        // Remove trailing newline from fgets
        message[strcspn(message, "\n")] = 0;

        if (strcmp(message, "exit") == 0) {
            printf("Exiting the Spam Detection System! May your inbox stay spam-free!\n");
            break;
        }

        is_spam(message);
        printf("\n");
    }
}

int main() {
    simulate_inbox();
    return 0;
}