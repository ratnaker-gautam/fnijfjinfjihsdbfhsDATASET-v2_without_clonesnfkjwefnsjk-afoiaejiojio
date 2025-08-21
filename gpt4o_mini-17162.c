//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TEXT_SIZE 1000
#define MAX_WORD_SIZE 100
#define MAX_WORD_COUNT 200

// Structure to hold a word and its frequency
typedef struct {
    char word[MAX_WORD_SIZE];
    int frequency;
} WordFreq;

// Function to tokenize the input text into words
int tokenize(const char* text, char words[MAX_WORD_COUNT][MAX_WORD_SIZE]) {
    int count = 0;
    const char* delimiter = " ,.-\n";
    char* token;
    char* text_copy = strdup(text);  // Create a mutable copy of the text

    // Tokenize the text
    token = strtok(text_copy, delimiter);
    while (token != NULL && count < MAX_WORD_COUNT) {
        strcpy(words[count], token);
        count++;
        token = strtok(NULL, delimiter);
    }

    free(text_copy);  // Clean up the duplicated text
    return count;
}

// Function to count the frequency of each unique word
int count_word_frequencies(char words[MAX_WORD_COUNT][MAX_WORD_SIZE], int word_count, WordFreq frequencies[MAX_WORD_COUNT]) {
    int freq_count = 0;

    for (int i = 0; i < word_count; i++) {
        bool found = false;
        for (int j = 0; j < freq_count; j++) {
            if (strcmp(words[i], frequencies[j].word) == 0) {
                frequencies[j].frequency++;
                found = true;
                break;
            }
        }
        if (!found) {
            // New word, add it to the frequencies list
            strcpy(frequencies[freq_count].word, words[i]);
            frequencies[freq_count].frequency = 1;
            freq_count++;
        }
    }
    return freq_count;
}

// Function to sort the words by frequency (in descending order)
int compare(const void* a, const void* b) {
    WordFreq* wf1 = (WordFreq*)a;
    WordFreq* wf2 = (WordFreq*)b;
    return wf2->frequency - wf1->frequency;  // Descending order
}

// Function to summarize the text based on the most frequent words
void summarize_text(WordFreq frequencies[MAX_WORD_COUNT], int freq_count, int summary_length) {
    printf("\nSummary:\n");
    for (int i = 0; i < summary_length && i < freq_count; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].frequency);
    }
}

int main() {
    char text[MAX_TEXT_SIZE];
    char words[MAX_WORD_COUNT][MAX_WORD_SIZE];
    WordFreq frequencies[MAX_WORD_COUNT];
    
    printf("Enter the text to summarize (end with EOF - Ctrl+D):\n");
    
    // Reading multiline input until EOF
    size_t total_length = 0;
    while (fgets(text + total_length, sizeof(text) - total_length, stdin) != NULL) {
        total_length += strlen(text + total_length);
        if (total_length >= MAX_TEXT_SIZE - 1) break; // Prevent overflow
    }

    // Print the original text
    printf("\nOriginal Text:\n%s\n", text);

    // Tokenize the text into words
    int word_count = tokenize(text, words);
    
    // Count word frequencies
    int freq_count = count_word_frequencies(words, word_count, frequencies);

    // Sort frequencies to prepare for summarization
    qsort(frequencies, freq_count, sizeof(WordFreq), compare);

    // Get the desired summary length from the user
    int summary_length;
    printf("Enter the number of most frequent words to display in the summary: ");
    scanf("%d", &summary_length);

    // Summarize the text
    summarize_text(frequencies, freq_count, summary_length);

    return 0;
}