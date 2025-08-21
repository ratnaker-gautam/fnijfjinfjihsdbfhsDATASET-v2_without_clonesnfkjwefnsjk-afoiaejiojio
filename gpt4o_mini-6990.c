//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 2000

// Structure to hold word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFreq;

// Function to tokenize the text and populate word frequencies
int tokenize_text(const char *text, WordFreq *word_freqs) {
    char *text_copy = strdup(text);
    char *token = strtok(text_copy, " ,.?!;:\n");
    int word_count = 0;

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < word_count; i++) {
            if (strcmp(word_freqs[i].word, token) == 0) {
                word_freqs[i].frequency++;
                found = 1;
                break;
            }
        }

        // If it's a new word, add it to the frequencies
        if (!found && word_count < MAX_WORDS) {
            strcpy(word_freqs[word_count].word, token);
            word_freqs[word_count].frequency = 1;
            word_count++;
        }
        
        token = strtok(NULL, " ,.?!;:\n");
    }

    free(text_copy);
    return word_count;
}

// Function to sort word frequencies in descending order
void sort_word_freqs(WordFreq *word_freqs, int word_count) {
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (word_freqs[i].frequency < word_freqs[j].frequency) {
                WordFreq temp = word_freqs[i];
                word_freqs[i] = word_freqs[j];
                word_freqs[j] = temp;
            }
        }
    }
}

// Function to summarize the text based on word frequency
void summarize_text(WordFreq *word_freqs, int word_count, int summary_length) {
    printf("Summary of text:\n");
    for (int i = 0; i < summary_length && i < word_count; i++) {
        printf("%s: %d\n", word_freqs[i].word, word_freqs[i].frequency);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    WordFreq word_freqs[MAX_WORDS];

    // Getting input from the user
    printf("Enter the text to summarize (end with EOF):\n");
    int length = 0;
    while (fgets(text + length, MAX_TEXT_LENGTH - length, stdin) != NULL) {
        length += strlen(text + length);
        if (length >= MAX_TEXT_LENGTH) {
            break;
        }
    }

    // Tokenizing the text and counting word frequencies
    int word_count = tokenize_text(text, word_freqs);

    // Sorting the word frequencies
    sort_word_freqs(word_freqs, word_count);

    // Output a summary of the most frequent words
    int summary_length = 10; // Change this value for shorter or longer summaries
    summarize_text(word_freqs, word_count, summary_length);

    return 0;
}