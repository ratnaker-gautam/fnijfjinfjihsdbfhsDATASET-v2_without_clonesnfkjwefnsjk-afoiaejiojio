//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 256
#define SPAM_THRESHOLD 5
#define SPAM_WORDS_COUNT 3

// A structure to hold spam-related data
typedef struct {
    char* spam_words[SPAM_WORDS_COUNT];
} SpamFilter;

// Function to initialize the SpamFilter with predefined spam words
void initialize_spam_filter(SpamFilter *filter) {
    filter->spam_words[0] = "FREE";
    filter->spam_words[1] = "WIN";
    filter->spam_words[2] = "CASH";
}

// Function to check if a word is a spam word
int is_spam_word(char *word, SpamFilter *filter) {
    for (int i = 0; i < SPAM_WORDS_COUNT; i++) {
        if (strcasecmp(word, filter->spam_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to count spam words in a message
int count_spam_words(char *message, SpamFilter *filter) {
    int count = 0;
    char *token = strtok(message, " ");
    while (token != NULL) {
        // Clean token by removing punctuation
        for (int i = 0; token[i]; i++) {
            token[i] = toupper(token[i]); // Convert to uppercase for comparison
        }
        
        if (is_spam_word(token, filter)) {
            count++;
        }
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to check if a message is spam
int is_spam_message(char *message, SpamFilter *filter) {
    int spam_word_count = count_spam_words(message, filter);
    if (spam_word_count >= SPAM_THRESHOLD) {
        return 1; // It's a spam message
    }
    return 0; // Not a spam message
}

// Main function to demonstrate the spam detection process
int main() {
    SpamFilter filter;
    initialize_spam_filter(&filter);

    char message[MAX_MESSAGE_LENGTH];

    printf("Welcome to the Spam Detection System!\n");
    printf("Please enter a message (type 'exit' to stop):\n");

    while (1) {
        printf("Message: ");
        fgets(message, MAX_MESSAGE_LENGTH, stdin);

        // Remove newline character from fgets
        message[strcspn(message, "\n")] = '\0';

        if (strcasecmp(message, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        if (is_spam_message(message, &filter)) {
            printf("Alert: The message is considered spam!\n");
        } else {
            printf("The message seems to be clean from spam.\n");
        }
    }

    return 0;
}