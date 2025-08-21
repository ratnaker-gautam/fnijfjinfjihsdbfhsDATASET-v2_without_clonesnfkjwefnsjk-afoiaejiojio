//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_LEN 100

// List of common spam words
char *spam_words[] = {
    "free", "money", "win", "prize", "offer", "deal",
    "click", "buy", "urgent", "limited time", "act now", "guaranteed"
};

// List of common spam phrases
char *spam_phrases[] = {
    "you've won", "click here", "act now", "don't miss out",
    "limited time offer", "money back guarantee"
};

// Check if the message contains any spam words
int has_spam_words(char *message) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strstr(message, spam_words[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

// Check if the message contains any spam phrases
int has_spam_phrases(char *message) {
    for (int i = 0; i < MAX_LEN; i++) {
        if (strstr(message, spam_phrases[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

// Check if the message is spam
int is_spam(char *message) {
    return has_spam_words(message) || has_spam_phrases(message);
}

int main() {
    char message[MAX_LEN];

    // Get the message from the user
    printf("Enter the message: ");
    fgets(message, MAX_LEN, stdin);

    // Check if the message is spam
    if (is_spam(message)) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}