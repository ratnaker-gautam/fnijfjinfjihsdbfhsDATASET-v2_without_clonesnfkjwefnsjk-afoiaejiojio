//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define SPAM_THRESHOLD 5 // Number of spam words allowed per message
#define SPAM_WORDS_FILE "spam_words.txt"

// Function to read the spam words from a file
int read_spam_words(char **spam_words) {
    FILE *file = fopen(SPAM_WORDS_FILE, "r");
    if (file == NULL) {
        perror("Error opening spam words file");
        return -1;
    }
    
    int count = 0;
    char word[50];
    while (fgets(word, sizeof(word), file)) {
        // Remove newline character
        word[strcspn(word, "\n")] = 0;
        spam_words[count] = strdup(word);
        count++;
    }
    fclose(file);
    return count;
}

// Function to check if a message contains spam words
int is_spam_message(const char *message, char **spam_words, int spam_word_count) {
    int spam_count = 0;
    
    // Tokenize the message to extract words
    char *msg_copy = strdup(message);
    char *token = strtok(msg_copy, " ,.!?;");
    
    while (token != NULL) {
        // Convert token to lowercase for case-insensitive comparison
        for (char *p = token; *p; ++p) *p = tolower(*p);
        
        // Check if the token is in spam words list
        for (int i = 0; i < spam_word_count; i++) {
            if (strcmp(token, spam_words[i]) == 0) {
                spam_count++;
                break; // No need to check further spam words
            }
        }
        token = strtok(NULL, " ,.!?;");
    }
    
    free(msg_copy);
    return spam_count > SPAM_THRESHOLD;
}

// Function to analyze messages for spam
void analyze_messages(FILE *input_file, char **spam_words, int spam_word_count) {
    char line[MAX_LINE_LENGTH];
    int message_count = 0;
    int spam_message_count = 0;

    while (fgets(line, sizeof(line), input_file)) {
        message_count++;
        // Remove newline character
        line[strcspn(line, "\n")] = 0;

        if (is_spam_message(line, spam_words, spam_word_count)) {
            spam_message_count++;
            printf("Spam message detected: %s\n", line);
        }
    }

    printf("Total messages analyzed: %d\n", message_count);
    printf("Total spam messages detected: %d\n", spam_message_count);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <messages_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *spam_words[100];
    int spam_word_count = read_spam_words(spam_words);
    if (spam_word_count < 0) {
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening messages file");
        return EXIT_FAILURE;
    }

    analyze_messages(input_file, spam_words, spam_word_count);

    // Clean up
    for (int i = 0; i < spam_word_count; i++) {
        free(spam_words[i]);
    }
    fclose(input_file);
    
    return EXIT_SUCCESS;
}