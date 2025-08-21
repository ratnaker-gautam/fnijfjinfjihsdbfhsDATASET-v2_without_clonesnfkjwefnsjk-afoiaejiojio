//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 200
#define STOP_WORDS_COUNT 10

// List of common stop words
const char* stop_words[STOP_WORDS_COUNT] = {
    "the", "is", "at", "which", "on", "for", "to", "a", "and", "in"
};

// Structure to hold word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function to check if a word is a stop word
int is_stop_word(const char* word) {
    for (int i = 0; i < STOP_WORDS_COUNT; i++) {
        if (strcmp(word, stop_words[i]) == 0) {
            return 1; // Found in stop words
        }
    }
    return 0; // Not a stop word
}

// Function to convert a string to lowercase
void to_lowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to sort words by frequency
int compare(const void* a, const void* b) {
    return ((WordCount*)b)->count - ((WordCount*)a)->count; // Sort in descending order
}

// Function to print the summary
void print_summary(WordCount* word_counts, int unique_words) {
    printf("Top 10 Words:\n");
    for (int i = 0; i < unique_words && i < 10; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

// Main function
int main() {
    char text[MAX_TEXT_LENGTH];
    WordCount word_counts[MAX_WORDS];
    int word_count = 0;

    printf("Enter your text (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(text, MAX_TEXT_LENGTH, stdin);
    // Remove newline character from input
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }
    
    // Tokenization
    char* token = strtok(text, " ,.!?;:\n");
    while (token != NULL) {
        to_lowercase(token);
        if (!is_stop_word(token)) {
            // Search if the word already exists in the word count
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(word_counts[i].word, token) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    break;
                }
            }
            // If word not found, add it to the list
            if (!found && word_count < MAX_WORDS) {
                strcpy(word_counts[word_count].word, token);
                word_counts[word_count].count = 1;
                word_count++;
            }
        }
        token = strtok(NULL, " ,.!?;:\n");
    }

    // Sort words by frequency
    qsort(word_counts, word_count, sizeof(WordCount), compare);

    // Print the summary
    print_summary(word_counts, word_count);

    return 0;
}