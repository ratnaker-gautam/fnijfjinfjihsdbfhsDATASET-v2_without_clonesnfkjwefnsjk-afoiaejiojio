//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum lengths for various components
#define MAX_TEXT_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 200

// Struct to hold word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Function to compare two WordFrequency structures for sorting
int compare(const void *a, const void *b) {
    return ((WordFrequency *)b)->count - ((WordFrequency *)a)->count;
}

// Function to tokenize input text and populate word frequencies
int tokenize_text(const char *text, WordFrequency *word_freq) {
    char *token;
    int word_count = 0;
    char *text_copy = strdup(text); // Create a modifiable copy of the text

    // Convert text to lowercase to treat words case-insensitively
    for (int i = 0; text_copy[i]; i++) {
        text_copy[i] = tolower(text_copy[i]);
    }

    // Tokenize the text based on non-alphabetic characters
    token = strtok(text_copy, " ,.-!?;:\n\r");
    while (token != NULL) {
        // Check if the token is not an empty string
        if (strlen(token) > 0) {
            // Check if the word exists in the word_freq array
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(word_freq[i].word, token) == 0) {
                    word_freq[i].count++;
                    found = 1;
                    break;
                }
            }
            // If the word is not in the list, add it
            if (!found && word_count < MAX_WORDS) {
                strcpy(word_freq[word_count].word, token);
                word_freq[word_count].count = 1;
                word_count++;
            }
        }
        token = strtok(NULL, " ,.-!?;:\n\r");
    }

    free(text_copy); // Free the duplicated text
    return word_count;
}

// Function to summarize the text
void summarize_text(const char *text) {
    WordFrequency word_freq[MAX_WORDS];
    int total_words = tokenize_text(text, word_freq);

    // Sort the word frequencies in descending order
    qsort(word_freq, total_words, sizeof(WordFrequency), compare);

    // Print the word frequencies
    printf("\n--- Text Summary ---\n");
    for (int i = 0; i < total_words && i < 10; i++) { // Print top 10 words
        printf("%s: %d\n", word_freq[i].word, word_freq[i].count);
    }
    printf("---------------------\n");
}

int main() {
    char input_text[MAX_TEXT_LENGTH];

    // Get the input text from the user
    printf("Enter your text (max %d characters). Type 'END' on a new line to finish:\n", MAX_TEXT_LENGTH);
    
    // Read lines until "END" is encountered
    char line[256];
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strncmp(line, "END", 3) == 0 && strlen(line) == 4) {
            break; // Exit on "END"
        }
        strncat(input_text, line, sizeof(input_text) - strlen(input_text) - 1);
    }

    // Call the summarization function
    summarize_text(input_text);

    return 0;
}