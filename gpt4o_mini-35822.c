//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGE_LENGTH 1024
#define SPAM_WORDS_COUNT 10
#define SPAM_WORD_LENGTH 30

// List of common spam words (for demonstration)
const char *spam_words[SPAM_WORDS_COUNT] = {
    "win", "free", "winner", "prize", "cash", 
    "urgent", "discount", "limited", "act now", "click here"
};

// Function to load spam words from a file
void load_spam_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open spam words file");
        exit(EXIT_FAILURE);
    }

    char word[SPAM_WORD_LENGTH];
    int i = 0;

    while (fgets(word, sizeof(word), file) && i < SPAM_WORDS_COUNT) {
        word[strcspn(word, "\n")] = '\0';  // Remove the newline character
        spam_words[i] = strdup(word);      // Allocate memory and store word
        i++;
    }
    fclose(file);
}

// Function to check for spam in a message
bool is_spam(const char *message) {
    for (int i = 0; i < SPAM_WORDS_COUNT; i++) {
        if (strstr(message, spam_words[i]) != NULL) {
            return true; // Spam word found
        }
    }
    return false; // No spam words found
}

// Function to log spam messages
void log_spam(const char *message) {
    FILE *log_file = fopen("spam_log.txt", "a");
    if (!log_file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(log_file, "Spam Message: %s\n", message);
    fclose(log_file);
}

// Function to process user messages
void process_messages() {
    char message[MAX_MESSAGE_LENGTH];

    printf("Enter your messages (type 'exit' to quit):\n");

    while (true) {
        printf("> ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0'; // Remove the newline character
        
        if (strcmp(message, "exit") == 0) {
            break; // Exit the loop
        }

        if (is_spam(message)) {
            printf("SPAM DETECTED!\n");
            log_spam(message);
        } else {
            printf("Message is clean.\n");
        }
    }
}

int main(int argc, char *argv[]) {
    // Load spam words from a file if provided
    if (argc > 1) {
        load_spam_words(argv[1]);
    }

    // Process messages
    process_messages();

    // Free allocated spam word memory
    for (int i = 0; i < SPAM_WORDS_COUNT; i++) {
        free((char *)spam_words[i]);
    }

    return 0;
}