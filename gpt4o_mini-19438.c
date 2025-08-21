//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SUMMARY_LENGTH 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_end_of_word(char c) {
    return !isalpha(c);
}

int compare_word_counts(const void *a, const void *b) {
    return ((WordCount *)b)->count - ((WordCount *)a)->count;
}

void extract_words(const char *text, WordCount *wordCounts, int *wordCountSize) {
    char buffer[MAX_WORD_LENGTH];
    int index = 0;
    *wordCountSize = 0;

    for (int i = 0; text[i]; i++) {
        if (is_end_of_word(text[i])) {
            if (index > 0) {
                buffer[index] = '\0';
                to_lowercase(buffer);

                // Check if the word is already in the array
                int found = 0;
                for (int j = 0; j < *wordCountSize; j++) {
                    if (strcmp(wordCounts[j].word, buffer) == 0) {
                        wordCounts[j].count++;
                        found = 1;
                        break;
                    }
                }

                if (!found && *wordCountSize < MAX_WORD_LENGTH) {
                    strcpy(wordCounts[*wordCountSize].word, buffer);
                    wordCounts[*wordCountSize].count = 1;
                    (*wordCountSize)++;
                }
                index = 0; // Reset index for the next word
            }
        } else {
            buffer[index++] = text[i];
            if (index >= MAX_WORD_LENGTH - 1) {
                index--; // Prevent buffer overflow
            }
        }
    }
}

void print_summary(WordCount *wordCounts, int wordCountSize, int top_n) {
    printf("Top %d words:\n", top_n);
    for (int i = 0; i < top_n && i < wordCountSize; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    WordCount wordCounts[MAX_WORD_LENGTH];
    int wordCountSize;

    printf("Enter the text you want to summarize (max %d characters, end with EOF):\n", MAX_TEXT_LENGTH);
    
    // Read text input until EOF (Ctrl+D in UNIX/Linux)
    if (fread(text, sizeof(char), MAX_TEXT_LENGTH, stdin)<0)
    {
        fprintf(stderr, "Error reading input\n");
        return EXIT_FAILURE;
    }

    // Process the text and extract word counts
    extract_words(text, wordCounts, &wordCountSize);
    
    // Sort the word counts in descending order
    qsort(wordCounts, wordCountSize, sizeof(WordCount), compare_word_counts);
    
    // Generate summary
    int top_n = 10; // Number of top words to display
    print_summary(wordCounts, wordCountSize, top_n);

    return EXIT_SUCCESS;
}