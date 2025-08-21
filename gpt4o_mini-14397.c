//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_SPAM_WORDS 10

// Function to check if a word is in the spam list
int is_spam_word(const char *word, const char *spam_words[], int spam_count) {
    for (int i = 0; i < spam_count; i++) {
        if (strcmp(word, spam_words[i]) == 0) {
            return 1; // Spam word found
        }
    }
    return 0; // Not a spam word
}

// Function to detect spam in the given text
float detect_spam(const char *text, const char *spam_words[], int spam_count) {
    char *token;
    int total_words = 0;
    int spam_count_found = 0;

    char *text_copy = strdup(text); // Create a modifiable copy of the input text
    token = strtok(text_copy, " ,.!?;:\n"); // Tokenize based on common delimiters

    while (token != NULL) {
        total_words++;
        if (is_spam_word(token, spam_words, spam_count)) {
            spam_count_found++;
        }
        token = strtok(NULL, " ,.!?;:\n");
    }
    
    free(text_copy); // Free the duplicated string
    if (total_words == 0) return 0.0; // Avoid division by zero

    return ((float)spam_count_found / total_words) * 100; // Return spam percentage
}

int main() {
    const char *spam_words[MAX_SPAM_WORDS] = {
        "free", "win", "winner", "click", "buy", "credit", "urgent", "offer", "limited", "prize"
    };
    int spam_count = 10;
    
    char text[MAX_TEXT_LENGTH];

    printf("Sherlock Holmes Spam Detection System\n");
    printf("Please enter the text to be examined (max 1024 characters):\n");

    // Input text
    if (fgets(text, sizeof(text), stdin) == NULL) {
        printf("Error reading input.\n");
        return 1;
    }

    // Remove newline character that fgets adds
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }

    // Detect spam
    float spam_percentage = detect_spam(text, spam_words, spam_count);

    // Output result in truly Holmesian fashion
    if (spam_percentage > 0) {
        printf("Elementary, my dear Watson! The spam likelihood is: %.2f%%\n", spam_percentage);
        if (spam_percentage > 50.0) {
            printf("Warning! The message seems highly spammy! 🔍\n");
        } else {
            printf("The message contains some spam, but it's bearable.\n");
        }
    } else {
        printf("No spam detected, a genuine message indeed!\n");
    }

    return 0;
}